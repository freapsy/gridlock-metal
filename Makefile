# Apple Silicon, macOS 15+. See README.md for Blood 0.0.23.
CXX = clang++ -std=c++17 -arch arm64 -mmacosx-version-min=15.0
BLOOD ?= blood
FW = -framework Cocoa -framework OpenGL -framework CoreText -framework CoreGraphics -framework AudioToolbox -framework Metal -framework MetalFX \
     -framework QuartzCore -framework ImageIO -framework GameController -framework CoreHaptics -framework IOKit -lcompression
GAME = gridlock.cpp src/cabin_sky.bin $(wildcard *.h src/*.h src/*.inc src/hero_*.bin src/hero_*.jpg src/frau_*.bin src/frau_*.jpg)
HOST = -iquote build -iquote . -iquote src -include runtime.h
SYS = build/gfx_metal.o build/pad.o build/rubble.o build/libJolt.a build/grid.a
TESTS = $(patsubst tests/%.cpp,build/%,$(wildcard tests/*.cpp))
APP = build/GRIDLOCK Blood.app
ENGINE = $(shell find engine -type f \( -name '*.blood' -o -name '*.c' -o -name '*.h' \))
$(shell mkdir -p build)

app: build/game
	mkdir -p "$(APP)/Contents/MacOS" "$(APP)/Contents/Resources"
	cp build/game "$(APP)/Contents/MacOS/gridlock"
	cp Info.plist "$(APP)/Contents/Info.plist"
	cp Gridlock.icns assets/*.bin assets/*.jpg "$(APP)/Contents/Resources/"
	rm -f "$(APP)/Contents/Resources/street-voices.bin"
	if [ -n "$(STREET_VOICES)" ]; then cp "$(STREET_VOICES)" "$(APP)/Contents/Resources/street-voices.bin"; fi
	mkdir -p "$(APP)/Contents/Resources/rooms"
	cp assets/rooms/*.json "$(APP)/Contents/Resources/rooms/"
	ditto LICENSES "$(APP)/Contents/Resources/LICENSES"
	cp CREDITS.md THIRD_PARTY.md "$(APP)/Contents/Resources/"
	codesign -s - --force "$(APP)"
	codesign --verify --strict --deep "$(APP)"

dev: build/dev
check: build/grid.h
	$(CXX) $(HOST) -fsyntax-only gridlock.cpp
blood-test:
	cd engine && "$(BLOOD)" test --release
tests: $(TESTS)
build/grid.h: $(ENGINE)
	cd engine && "$(BLOOD)" build gridlock --release --emit staticlib --emit-header ../build/grid.h -o ../build/grid.a
build/grid.a: build/grid.h
	@test -f $@ || { echo "Remove build/grid.h and rebuild to regenerate the archive"; exit 1; }
build/game.o: $(GAME) build/grid.h
	$(CXX) $(HOST) -O2 -c gridlock.cpp -o $@
build/dev.o: $(GAME) build/grid.h
	$(CXX) $(HOST) -O1 -c gridlock.cpp -o $@
build/game build/dev: build/%: build/%.o $(SYS)
	$(CXX) $^ -o $@ $(FW)
JOLT = $(shell find third_party/jolt/Jolt -name '*.cpp')
build/jolt/%.o: third_party/jolt/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) -O3 -DNDEBUG -Ithird_party/jolt -c $< -o $@
build/libJolt.a: $(JOLT:third_party/jolt/%.cpp=build/jolt/%.o)
	ar rcs $@ $^
build/rubble.o: src/rubble.cpp src/rubble.h
	$(CXX) -O2 -DNDEBUG -Ithird_party/jolt -c $< -o $@
build/gfx_metal.o: src/gfx_metal.mm src/gfx.h src/meadow_metal.inc src/meadow_shader.inc build/grid.h runtime.h
	$(CXX) $(HOST) -O2 -fobjc-arc -c $< -o $@
build/%.o: src/%.mm src/gfx.h src/pad.h
	$(CXX) -O2 -fobjc-arc -c $< -o $@
# The M4 car benchmark should use the release host's optimization level.
build/armtest.o: tests/closest.h
build/bandit_parts.o build/block_light.o: tests/look.cpp
build/bandit.o: tests/bandit.cpp tests/look.cpp $(GAME) $(wildcard tests/*.h) build/grid.h
	$(CXX) $(HOST) -O2 -c $< -o $@
build/%.o: tests/%.cpp $(GAME) $(wildcard tests/*.h) build/grid.h
	$(CXX) $(HOST) -O1 -c $< -o $@
$(TESTS): build/%: build/%.o $(SYS)
	$(CXX) $^ -o $@ $(FW)
.PRECIOUS: build/%.o
.PHONY: tests app dev check blood-test
