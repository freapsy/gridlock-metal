#!/usr/bin/python3
"""Build a local, optional GSV1 pack from completed production takes.

/usr/bin/python3 tools/street_voices.py all.index export/ subset.bin
/usr/bin/python3 tools/street_voices.py all.index main.zip full.bin --cues cues.json

The 105 subset reads tracks.jsonl and opus/*.opus with ffmpeg. The complete
production ZIP uses libopusfile + FFmpeg's libswresample in process and checks
the adjacent .hash file if present. No network access or unpacked audio files.

Optional --review check.json maps IDs of flagged lines to a manual decision,
e.g. {"example_01": {"use": true, "start": 0.1, "end": 2.5, "reason": "Clean phrase"}}.
Times in seconds are optional. A withheld half blocks its entire dialogue pair.
"""
import argparse
import audioop
import ctypes as ct
from ctypes.util import find_library
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import multiprocessing
import tempfile
import unicodedata
import zipfile
import zlib

# Keep in step with streetlife.h's table. No context-free use of dialogue pairs,
# police orders, time-specific greetings or lines that assume an injury.
groups = [
    "greet greet_back ask", "regular", "compliment", "farewell", "prior_bump",
    "prior_threat", "bump_repeat", "prior_car", "horn", "near_miss",
    "crash_witness", "mutter mutter_happy",
    "call_home call_late call_work call_badline call_gossip", "bump",
    "weapon_seen", "shots_near", "stare", "car_theft",
]
events = {e:i+1 for i,g in enumerate(groups) for e in g.split()}
actors = set(range(1,13)) | set(range(43,65))
actors.remove(4)
record = struct.Struct("<6I")
def convert(item):
    r, root, track = item
    p = root/"opus"/(r["id"]+".opus")
    if not p.exists():
        return None
    data = p.read_bytes()
    if hashlib.sha256(data).hexdigest() != track["sha256"]:
        raise ValueError("Invalid take " + r["id"])
    pcm = subprocess.run(["ffmpeg","-v","error","-nostdin","-xerror","-i","pipe:0",
                          "-ac","1","-ar","22050","-f","s16le","pipe:1"],
                         input=data,stdout=subprocess.PIPE,check=True,timeout=10).stdout
    pcm = pcm[:len(pcm)//4*4]
    if not 22050//4 <= len(pcm)//2 <= 22050*6:
        return None
    encoded,_ = audioop.lin2adpcm(pcm,2,None)
    line = r["line"].replace("’","'").replace("…","...").replace("—","-").replace("–","-")
    if not line.isascii() or not line.isprintable() or not 1 <= len(line) <= 165:
        return None
    key = zlib.crc32(re.sub("[^a-z0-9]","",line.lower()).encode())
    return r["actor"],events[r["event"]],key,line.encode()+b"\0",encoded

def read_jsonl(path):
    with path.open(encoding="utf-8") as f:
        for line in f:
            if line.strip():
                yield json.loads(line)


def main(index,export,out):
    tracks = {r["id"]:r for r in read_jsonl(export/"tracks.jsonl")}
    todo, small_talk = [], []
    for r in read_jsonl(index):
        k=r["id"]
        if not re.fullmatch("[a-z0-9_]+",k) or r["actor"] not in actors or r["event"] not in events:
            continue
        if k not in tracks or tracks[k]["flags"] or "scene" in r:
            continue
        if r["event"]=="greet" and re.search(r"again|how['’]ve",r["line"],re.I):
            r = dict(r,event="regular")
        if r["event"]=="greet" and re.search(r"long time|morning|evening|afternoon",r["line"],re.I):
            continue
        # A wave is not a question about the recipient's day. Leave
        # conversational answers to paired encounters.
        if r["event"]=="greet_back" and r["line"]!="Hey, what's up?":
            continue
        if r["event"] in ("regular","compliment") and re.search(
            r"saved you|usual spot|regular|last week|jacket|shoes|shades|tonight|that thing",r["line"],re.I):
            continue
        item = r,export,tracks[k]
        if r["event"] == "ask":
            if r["line"] in ("Do you have the time?", "Hey, you got change for a five?",
                             "Is there an ATM around here?", "Do you know where the bus stops?"):
                small_talk.append(item)
        else:
            todo.append(item)
    # A passer-by with no neutral opener may answer a wave with a question.
    openers = {r["actor"] for r,_,_ in todo if events[r["event"]] in (1,3)}
    todo.extend(item for item in small_talk if item[0]["actor"] not in openers)
    text, table = bytearray(), []
    tmp=out.with_suffix(".partial")
    with ThreadPoolExecutor(max_workers=2) as pool, tmp.open("w+b") as f:
        # Audio payload last. Reserve a bounded directory in front.
        header = 12 + len(todo)*(record.size+166)
        f.seek(header)
        for item in pool.map(convert,todo):
            if item is None: continue
            actor,event,key,line,encoded=item
            table.append(record.pack(actor,event,key,len(text),f.tell(),len(encoded)))
            f.write(encoded)
            text.extend(line)
        if not table: raise ValueError("No matching takes")
        f.seek(0)
        f.write(struct.pack("<4sII",b"GSV1",len(table),len(text)))
        f.writelines(table)
        f.write(text)
    tmp.replace(out)
    print(len(table),"takes,",out.stat().st_size,"bytes")


REVIEW = 0x80000000
RATE = 22050
header = struct.Struct("<4sII")


def _lib(name):
    for base in ("/opt/homebrew/lib", "/usr/local/lib"):
        path = Path(base) / ("lib" + name + ".dylib")
        if path.is_file():
            return ct.CDLL(str(path))
    path = find_library(name)
    if not path:
        raise RuntimeError("Missing library: " + name)
    return ct.CDLL(path)


class Decoder:
    """Mono float from libopusfile (including Opus pre-skip and final trim).
    Convert with the same anti-aliasing filter as the subset ffmpeg command.
    """
    def __init__(self):
        ptr, integer = ct.c_void_p, ct.c_int
        pp = ct.POINTER(ptr)

        def bind(lib, name, result, *args):
            fn = getattr(lib, name)
            fn.argtypes, fn.restype = args, result
            return fn

        opus, av, swr = map(_lib, ("opusfile", "avutil", "swresample"))
        self.open = bind(opus, "op_open_memory", ptr, ct.c_char_p, ct.c_size_t, ptr)
        self.links = bind(opus, "op_link_count", integer, ptr)
        self.channels = bind(opus, "op_channel_count", integer, ptr, integer)
        self.total = bind(opus, "op_pcm_total", ct.c_int64, ptr, integer)
        self.read = bind(opus, "op_read_float", integer, ptr, ptr, integer, ptr)
        self.free = bind(opus, "op_free", None, ptr)
        # AVChannelLayout for a default mono layout, no custom channel map.
        self.mono = (ct.c_uint64 * 3)()
        bind(av, "av_channel_layout_default", None, ptr, integer)(self.mono, 1)
        fmt = bind(av, "av_get_sample_fmt", integer, ct.c_char_p)
        self.s16, self.flt = fmt(b"s16"), fmt(b"flt")
        self.alloc = bind(swr, "swr_alloc_set_opts2", integer, pp, ptr, integer,
                          integer, ptr, integer, integer, integer, ptr)
        self.init = bind(swr, "swr_init", integer, ptr)
        self.resample = bind(swr, "swr_convert", integer, ptr, pp, integer, pp, integer)
        self.release = bind(swr, "swr_free", None, pp)

    def decode(self, data, duration, limit, start=0, end=None):
        file = self.open(data, len(data), None)
        if not file:
            raise ValueError("Invalid Opus")
        try:
            n = self.total(file, -1)
            if (self.links(file) != 1 or self.channels(file, 0) != 1 or
                    not 0 < n <= limit * 48000 or not abs(n / 48000 - duration) < .0006):
                raise ValueError("Unexpected Opus format or duration")
            samples = (ct.c_float * n)()
            done = 0
            while done < n:
                count = self.read(file, ct.byref(samples, done * 4), n - done, None)
                if count <= 0:
                    raise ValueError("Incomplete Opus audio")
                done += count
        finally:
            self.free(file)

        context = ct.c_void_p()
        try:
            if (self.alloc(ct.byref(context), self.mono, self.s16, RATE, self.mono,
                           self.flt, 48000, 0, None) < 0 or self.init(context) < 0):
                raise ValueError("Cannot initialize resampler")
            capacity = (n * RATE + 47999) // 48000 + 64
            pcm = (ct.c_int16 * capacity)()
            src = ct.c_void_p(ct.addressof(samples))
            dest = ct.c_void_p(ct.addressof(pcm))
            count = self.resample(context, ct.byref(dest), capacity, ct.byref(src), n)
            if count < 0:
                raise ValueError("Resampling failed")
            dest.value += 2 * count
            tail = self.resample(context, ct.byref(dest), capacity - count, None, 0)
            if tail < 0 or abs(count + tail - n * RATE / 48000) > 1:
                raise ValueError("Unexpected resampled length")
            # Preserve the original boundaries and apply a 10 ms fade only at cuts.
            first = round(start * RATE)
            last = count + tail if end is None else min(count + tail, round(end * RATE))
            length = (last - first) // 2 * 2  # IMA stores two samples per byte.
            if length <= 0:
                raise ValueError("Empty cut")
            if start or end is not None:
                fade = min(RATE // 100, length // 2)
                for i in range(fade):
                    if first:
                        pcm[first+i] = round(pcm[first+i] * i / fade)
                    if last < count + tail:
                        pcm[first+length-1-i] = round(pcm[first+length-1-i] * i / fade)
            part = ct.string_at(ct.byref(pcm, first * 2), length * 2)
            return audioop.lin2adpcm(part, 2, None)[0]
        finally:
            self.release(ct.byref(context))


def subtitle(line):
    line = line.translate(str.maketrans({"’": "'", "‘": "'", "“": '"', "”": '"',
                                        "…": "...", "—": "-", "–": "-"}))
    line = "".join(c for c in unicodedata.normalize("NFKD", line)
                   if not unicodedata.combining(c))
    if not line.isascii() or not line.isprintable() or not 1 <= len(line) <= 165:
        raise ValueError("Invalid GSV1 subtitle")
    return line.encode("ascii") + b"\0"


def _unique(items):
    result = dict(items)
    if len(result) != len(items):
        raise ValueError("Duplicate JSON key")
    return result


def apply_review(tracks, review):
    """Validate all decisions up front. Never release based on a truthy string."""
    if not isinstance(review, dict):
        raise ValueError("Expected review decisions keyed by take ID")
    marked_scenes = {t["scene"] for t in tracks.values() if t["flags"] and "scene" in t}
    for t in tracks.values():
        t["blocked"] = bool(t["flags"])
        t["cut"] = (0, None)
        t["seconds"] = t["duration"]
    for k, decision in review.items():
        t = tracks.get(k)
        if not t or not (t["flags"] or t.get("scene") in marked_scenes):
            raise ValueError("Unknown or unflagged review ID " + k)
        if (not isinstance(decision, dict) or type(decision.get("use")) is not bool or
                not isinstance(decision.get("reason"), str) or not decision["reason"].strip() or
                set(decision) - {"use", "reason", "start", "end"}):
            raise ValueError("Invalid review decision " + k)
        t["blocked"] = not decision["use"]
        if t["blocked"]:
            continue
        start, end = decision.get("start", 0), decision.get("end", t["duration"])
        if (type(start) not in (int, float) or type(end) not in (int, float) or
                not 0 <= start < end <= t["duration"] or end - start > 15):
            raise ValueError("Invalid reviewed interval " + k)
        t["cut"] = (start, decision.get("end"))
        t["seconds"] = end - start


def full_rows(index, archive, cues, review=None, retakes=None):
    """Match both manifests by ID, then restore scene order, not ZIP order."""
    if (not isinstance(cues, dict) or
            any(type(n) is not int or not 0 < n < REVIEW for n in cues.values()) or
            len(set(cues.values())) != len(cues)):
        raise ValueError("Duplicate or invalid cue number")
    rows = list(read_jsonl(index))
    tracks = json.loads(archive.read("index.json"), object_pairs_hook=_unique)["clips"]
    by_id = {t["id"]: t for t in tracks}
    if not (0 < len(rows) == len({r["id"] for r in rows}) == len(by_id) == len(tracks) <= 20000):
        raise ValueError("Duplicate or missing ID")
    files = {"index.json"}
    scenes = {}
    for r in rows:
        k = r["id"]
        t = by_id.get(k)
        if (not t or not re.fullmatch("[a-z0-9_]+", k) or
                type(r["actor"]) is not int or not 1 <= r["actor"] <= 64 or
                any(t.get(a) != v for a, v in r.items()) or
                t.get("turn") != r.get("turn") or t.get("scene") != r.get("scene") or
                t["file"] != f'{r["actor"]:02d}/{k}.opus' or not isinstance(t["flags"], list)):
            raise ValueError("Inconsistent take " + k)
        files.add(t["file"])
        if r["event"] == "chat":
            if not r.get("scene") or r.get("turn") not in (1, 2):
                raise ValueError("Missing scene or turn " + k)
            pair = scenes.setdefault(r["scene"], {})
            if r["turn"] in pair:
                raise ValueError("Duplicate dialogue turn " + k)
            pair[r["turn"]] = t
        elif "turn" in r or "scene" in r:
            raise ValueError("Unexpected paired event " + k)
    names = archive.namelist()
    if len(files) != len(names) or files != set(names):
        raise ValueError("ZIP file list disagrees with index")
    if any(len(pair) != 2 for pair in scenes.values()):
        raise ValueError("Incomplete dialogue pair")

    apply_review(by_id, {} if review is None else review)
    # An approved new performance supersedes a rejected take, without
    # editing the source archive, manifest, transcript or actor.
    if retakes:
        manifest = json.loads((retakes/"approved.json").read_text(), object_pairs_hook=_unique)
        for k, item in manifest.items():
            t = by_id.get(k)
            if (not t or not t["blocked"] or item["actor"] != t["actor"] or
                    item["line"] != t["line"] or not 0.1 <= item["duration"] <= 15):
                raise ValueError("Invalid replacement " + k)
            t.update(blocked=False, replacement=str(retakes/(k+".opus")),
                     replacement_sha=item["sha256"], duration=item["duration"],
                     seconds=item["duration"], cut=(0,None))
    for r in rows:
        if r.get("turn") == 2:
            continue
        if r["event"] == "chat":
            pair = scenes[r["scene"]]
            group = [pair[1], pair[2]]
        else:
            group = [by_id[r["id"]]]
        flags = REVIEW if any(t["blocked"] for t in group) else 0
        for t in group:
            cue = t["event"] + str(t.get("turn", ""))
            if cue not in cues:
                raise ValueError("Missing cue " + cue)
            line = subtitle(t["line"])
            key = zlib.crc32(re.sub(b"[^a-z0-9]", b"", line.lower()))
            yield t, cues[cue] | flags, key, line


def _start_worker(path):
    global source_zip, decoder
    source_zip = zipfile.ZipFile(path)
    decoder = Decoder()


def _encode_take(t):
    data = source_zip.read(t["file"])
    if hashlib.sha256(data).hexdigest() != t["sha256"]:
        raise ValueError("Invalid take checksum " + t["id"])
    if "replacement" in t:
        data = Path(t["replacement"]).read_bytes()
        if hashlib.sha256(data).hexdigest() != t["replacement_sha"]:
            raise ValueError("Invalid replacement checksum " + t["id"])
    try:
        encoded = decoder.decode(data, t["duration"], 48 if t["flags"] else 15, *t["cut"])
    except ValueError as exc:
        raise ValueError(t["id"] + ": " + str(exc)) from exc
    return t["id"], encoded


def digest(path):
    sha = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            sha.update(chunk)
    return sha.hexdigest()


def verify(path, rows, checksums):
    """Read back directory, exact captions and encoded audio before publishing."""
    with path.open("rb") as f:
        tag, n, size = header.unpack(f.read(header.size))
        if tag != b"GSV1" or n != len(rows) or n != len(checksums) or not 0 < size <= 4000000:
            raise ValueError("Invalid GSV1 header")
        table = f.read(record.size * n)
        captions = f.read(size)
        pos = 0
        for i, (t, cue, phrase, line) in enumerate(rows):
            fields = record.unpack_from(table, i * record.size)
            length = fields[-1]
            if (fields[:-1] != (t["actor"], cue, phrase, pos, f.tell()) or
                    captions[pos:pos+len(line)] != line or
                    not 0 < length <= RATE * (48 if cue & REVIEW else 15) // 2 or
                    abs(length * 2 / RATE - t["seconds"]) > .0008):
                raise ValueError("Invalid GSV1 entry " + t["id"])
            payload = f.read(length)
            if len(payload) != length or hashlib.sha256(payload).digest() != checksums[i]:
                raise ValueError("GSV1 payload mismatch " + t["id"])
            pos += len(line)
        if pos != size or f.read(1):
            raise ValueError("Trailing GSV1 data")


def pack_full(index, export, out, cues, review=None, workers=4, retakes=None):
    sha = export.with_suffix(".hash")
    if sha.exists() and digest(export) != sha.read_text().strip().lower():
        raise ValueError("ZIP checksum mismatch")
    with zipfile.ZipFile(export) as archive:
        rows = list(full_rows(index, archive, cues, review, retakes))
    Decoder()  # Fail before starting the process pool if required libraries are missing.
    checksums = []
    captions = b"".join(row[3] for row in rows)
    table = bytearray()
    tmp = tempfile.NamedTemporaryFile(dir=out.parent, prefix=out.name + ".", delete=False)
    path = Path(tmp.name)
    try:
        with tmp, multiprocessing.Pool(workers, _start_worker, (export,)) as pool:
            tmp.seek(header.size + record.size * len(rows) + len(captions))
            stream = pool.imap(_encode_take, (row[0] for row in rows), chunksize=8)
            offset = 0
            for i, (t, cue, phrase, line) in enumerate(rows, 1):
                k, encoded = next(stream)
                if k != t["id"]:
                    raise ValueError("Unexpected worker take " + k)
                table.extend(record.pack(t["actor"], cue, phrase, offset, tmp.tell(), len(encoded)))
                tmp.write(encoded)
                checksums.append(hashlib.sha256(encoded).digest())
                offset += len(line)
                if i % 2000 == 0:
                    print(i, "takes encoded", flush=True)
            tmp.seek(0)
            tmp.write(header.pack(b"GSV1", len(rows), len(captions)))
            tmp.write(table)
            tmp.write(captions)
        verify(path, rows, checksums)
        path.replace(out)
    finally:
        path.unlink(missing_ok=True)
    print(len(rows), "takes,", sum(bool(cue & REVIEW) for _,cue,_,_ in rows),
          "marked,", out.stat().st_size, "bytes, sha256", digest(out))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("index", type=Path)
    parser.add_argument("export", type=Path)
    parser.add_argument("out", type=Path)
    parser.add_argument("--cues", type=Path, help="Event to numeric cue JSON for full ZIPs")
    parser.add_argument("--review", type=Path, help="Manual review JSON for flagged takes")
    parser.add_argument("--retakes", type=Path, help="Local approved replacements for rejected clips")
    args = parser.parse_args()
    if args.retakes and (not args.review or not args.cues or args.retakes.resolve() in args.out.resolve().parents):
        parser.error("--retakes requires --review, --cues and separate output")
    inputs = [p for p in (args.export, args.index, args.review, args.cues) if p]
    if args.cues:
        inputs.append(args.export.with_suffix(".hash"))
    if any(args.out.resolve() == p.resolve() for p in inputs):
        parser.error("Output must not overwrite an input")
    if args.cues:
        cues = json.loads(args.cues.read_text(), object_pairs_hook=_unique)
        review = json.loads(args.review.read_text(), object_pairs_hook=_unique) if args.review else {}
        pack_full(args.index, args.export, args.out, cues, review, retakes=args.retakes)
    elif args.review:
        parser.error("--review requires --cues")
    elif args.export.is_dir():
        main(args.index, args.export, args.out)
    else:
        parser.error("Provide --cues for a complete production ZIP")
