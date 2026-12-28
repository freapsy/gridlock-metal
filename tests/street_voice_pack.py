"""Run /usr/bin/python3 -B tests/street_voice_pack.py. Uses only synthetic noise."""
import audioop
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest
import zipfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import street_voices as pack

CUES = {"greet": 1, "chat1": 19, "chat2": 20}
YES = {"use": True, "reason": "Checked"}


def noise(seconds):
    return subprocess.check_output([
        "ffmpeg", "-v", "error", "-f", "lavfi", "-i",
        f"anoisesrc=duration={seconds}:sample_rate=48000:seed=73:amplitude=0.25",
        "-c:a", "libopus", "-f", "opus", "pipe:1"])


class PackTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.clip = noise(1)

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.index = self.root / "all.index"
        self.archive = self.root / "input.zip"
        self.out = self.root / "voices.bin"
        self.rows = [
            dict(id="second", actor=3, event="chat", scene="pair", turn=2, line="Sure."),
            dict(id="solo", actor=1, event="greet", line="Hey, señor!"),
            dict(id="first", actor=2, event="chat", scene="pair", turn=1, line="Let’s go?")]
        self.index.write_text("".join(json.dumps(r)+"\n" for r in self.rows))
        self.write_zip()

    def write_zip(self, flagged=("first",), corrupt=False):
        tracks = []
        with zipfile.ZipFile(self.archive, "w") as archive:
            for r in reversed(self.rows):
                name = f'{r["actor"]:02d}/{r["id"]}.opus'
                archive.writestr(name, self.clip)
                tracks.append(dict(r, file=name, duration=1,
                                   flags=["long"] if r["id"] in flagged else [],
                                   sha256=hashlib.sha256(self.clip).hexdigest()))
            if corrupt:
                tracks[0]["sha256"] = "0"*64
            archive.writestr("index.json", json.dumps({"clips": tracks}))

    def manifest(self, review=None):
        with zipfile.ZipFile(self.archive) as z:
            return list(pack.full_rows(self.index, z, CUES, review))

    def test_pair_and_review(self):
        rows = self.manifest()
        self.assertEqual([r[0]["id"] for r in rows], ["solo", "first", "second"])
        self.assertEqual([r[1] for r in rows], [1, 0x80000013, 0x80000014])
        self.assertEqual([r[3] for r in rows], [b"Hey, senor!\0", b"Let's go?\0", b"Sure.\0"])
        self.write_zip(flagged=("first", "second"))
        for decisions in ({"first": YES}, {"second": YES},
                          {"first": dict(YES, use=False, end=.5), "second": YES}):
            self.assertEqual([r[1] for r in self.manifest(decisions)], [r[1] for r in rows])
        self.assertEqual([r[1] for r in self.manifest({"first": YES, "second": YES})], [1, 19, 20])

    def test_manual_cut(self):
        decisions = {"first": dict(YES, start=.2, end=.6)}
        review = self.root / "review.json"
        cues = self.root / "cues.json"
        review.write_text(json.dumps(decisions))
        cues.write_text(json.dumps(CUES))
        subprocess.run([sys.executable, "-B", pack.__file__, self.index, self.archive,
                        self.out, "--cues", cues, "--review", review], check=True)
        data = self.out.read_bytes()
        self.assertEqual(struct.unpack_from("<4sI", data), (b"GSV1", 3))
        entries = list(struct.iter_unpack("<6I", data[12:84]))
        self.assertEqual([r[1] for r in entries], [1, 19, 20])
        self.assertEqual([r[-1] for r in entries], [11025, 4410, 11025])
        offset, size = entries[1][-2:]
        pcm = audioop.adpcm2lin(data[offset:offset+size], 2, None)[0]
        self.assertGreater(audioop.rms(pcm, 2), 500)
        for edge in (pcm[:80], pcm[-80:]):
            self.assertLess(audioop.rms(edge, 2), .25 * audioop.rms(pcm, 2))

    def test_reject_invalid_review(self):
        for review in ({"first": {"use": True}}, {"unknown": YES}, {"solo": YES},
                       {"first": dict(YES, use="true")}, {"first": dict(YES, start=-1)},
                       {"first": dict(YES, start=.5, end=.2)}, {"first": dict(YES, end=2)}):
            with self.assertRaises(ValueError):
                self.manifest(review)
        with self.assertRaises(ValueError):
            json.loads('{"first":1,"first":2}', object_pairs_hook=pack._unique)

    def test_duration_limits(self):
        decoder = pack.Decoder()
        clip = noise(16)
        with self.assertRaises(ValueError):
            decoder.decode(clip, 16, 15)
        self.assertEqual(len(decoder.decode(clip, 16, 48)), 16*11025)
        self.assertEqual(len(decoder.decode(clip, 16, 48, end=2)), 2*11025)
        with self.assertRaises(ValueError):
            pack.apply_review({"first": {"duration": 16, "flags": ["long"]}}, {"first": YES})

    def test_reject_mismatch_and_preserve_destination(self):
        self.out.write_bytes(b"previous")
        self.write_zip(corrupt=True)
        with self.assertRaisesRegex(ValueError, "checksum"):
            pack.pack_full(self.index, self.archive, self.out, CUES, workers=1)
        self.assertEqual(self.out.read_bytes(), b"previous")
        self.rows[0]["id"] = "another"
        self.write_zip()
        with self.assertRaises(ValueError):
            self.manifest()

    def test_duplicate_cues_and_incomplete_pair(self):
        with zipfile.ZipFile(self.archive) as z, self.assertRaisesRegex(ValueError, "cue"):
            list(pack.full_rows(self.index, z, dict(CUES, chat2=19)))
        self.rows[0]["scene"] = "other"
        self.index.write_text("".join(json.dumps(r)+"\n" for r in self.rows))
        self.write_zip()
        with self.assertRaisesRegex(ValueError, "Incomplete dialogue"):
            self.manifest()

    def test_build_105_subset(self):
        (self.root / "opus").mkdir()
        (self.root / "opus/solo.opus").write_bytes(self.clip)
        track = dict(id="solo", flags=[], sha256=hashlib.sha256(self.clip).hexdigest())
        (self.root / "tracks.jsonl").write_text(json.dumps(track))
        self.index.write_text(json.dumps(dict(self.rows[1], line="Hey!")))
        pack.main(self.index, self.root, self.out)
        data = self.out.read_bytes()
        self.assertEqual(struct.unpack_from("<4s4I", data), (b"GSV1", 1, 5, 1, 1))
        self.assertEqual(data[36:41], b"Hey!\0")


if __name__ == "__main__":
    unittest.main()
