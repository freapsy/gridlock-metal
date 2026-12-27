// GRIDLOCK Blood, the actively maintained port of GRIDLOCK Metal.
// See README.md for the Blood toolchain, Apple frameworks and build steps.
// Based on Bijan Bowen's GRIDLOCK '02. See CREDITS.md and THIRD_PARTY.md.
//
//  CONTROLS (always listed at the bottom of the screen; TAB shows all of them)
//    W A S D / arrows  walk, drive, ride, steer      MOUSE ... look around
//    F ............... get in, steal it, get out     G ....... skateboard on / off
//    SPACE ........... jump, handbrake, ollie, hop   SHIFT ... sprint, manual, wheelie
//    J K L U I O N M . tricks on board, BMX and motorcycle
//    J or left click . punch, swing, fire            Q or right click ... aim
//    1 2 3 4 ......... fists, bat, pistol, SMG       X ....... crouch
//    E ............... talk, buy, answer the phone, grab a bumper on the board
//    Z ............... cinematic replay of the last trick, stunt or crash
//    H horn, siren     B radio, music     V look back     C camera     R back on the wheels
//    M city map        P or ESC pause     CMD F full screen
//
//  SECTIONS, in this order
//    core math - renderer and shaders - lettering - the map - the world (streets,
//    landmarks, bridge, New Jersey) and its streaming - people - vehicles - sound -
//    crash physics - two-wheelers - crowd - traffic - police - skating - the player -
//    replays - pickups - jobs - screens and saved progress - game loop and window
// ============================================================================

#ifndef __APPLE__
#error "This build targets macOS (Cocoa + OpenGL + Core Audio through the system frameworks)."
#endif

#define GL_SILENCE_DEPRECATION
#include <AudioToolbox/AudioToolbox.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>
#include <IOKit/ps/IOPSKeys.h>
#include <IOKit/ps/IOPowerSources.h>
#include <ImageIO/ImageIO.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl3.h>
#include <OpenGL/gl3ext.h>
#include "src/gfx.h"
#include "src/pad.h"
#include <dlfcn.h>
#include <fcntl.h>
#include <mach/mach_time.h>
#include <objc/message.h>
#include <objc/runtime.h>
#include <pwd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/sysctl.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <queue>
#include <random>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

// One program in one translation unit, for speed. The order matters: every part uses the ones above it.
// clang-format off
#include <ctime>
#include <cerrno>
#include <xlocale.h>
#include <future>
#include <dispatch/dispatch.h>
#include "src/core.h"         // core math, 315 lines
#include "src/renderer.h"     // renderer, 3108 lines
#include "night_mesh.h"
#include "src/rooms.h"        // light worked out beforehand for the rooms he can walk into
#include "src/text.h"         // signage + text, 321 lines
#include "src/map.h"          // the map, 1363 lines
#include "src/war_field.h"    // the battlefield in the quarry
#include "src/block_plan.h"   // the small map: where its houses stand
#include "src/block_nature.h" // vegetation and water of the Test Block
#include "src/world_base.h"   // the world, 245 lines
#include "src/owl_model.h"
#include "src/war_props.h"    // guns, towers, tents and wrecks of the war
#include "src/war_gear.h"     // tank, jet and what the soldiers wear
#include "src/street_parts.h" // street furniture for close by
#include "src/stump_parts.h"  // what stays in the pavement of what is knocked down
#include "src/yard_kit.h"     // tractor, shed, field wall, jetty and fallen tree of the small map
#include "src/wear_kit.h"     // cap, hat and backpack for close by
#include "src/auto_parts.h"   // engine
#include "src/city_kit.h"     // every building, prop and landmark of the city (struct Kit), 22302 lines
#include "src/world.h"        // the world and its streaming, 707 lines
#include "src/turf.h"         // blades of grass round the camera
#include "src/hotel.h"        // the hall one can drive through
#include "src/airlight.h"     // light from the sky and from sunny walls
#include "src/gait_data.h"    // recorded walk, run and sprint, written by tools/gaits.py
#include "src/take_data.h"    // recorded vault and climb, written by tools/takes.py
#include "src/getups.h"       // recorded getting up, written by tools/getups.py
#include "src/clip_data.h"    // recorded injured walk, written by tools/clips.py
#include "src/people.h"       // characters, 2455 lines
#include "src/sheet.h"        // sheet metal that folds and tears
#include "src/vehicles.h"     // vehicles, 7168 lines
#include "src/audio.h"        // audio, 6186 lines
#include "src/crash.h"        // driving and crashing, 4306 lines
#include "src/pocks.h"        // bullet holes in walls, posts and roads
#include "src/wounds.h"       // what a bullet does to a body
#include "src/drivers.h"      // computer drivers, 809 lines
#include "src/streetlife.h"   // street life, 4406 lines
#include "src/police.h"       // police and armed people, 194 lines
#include "src/skate.h"        // skating, 1576 lines
#include "src/fps.h"          // first person: magazine, reloading, recoil, the eye
#include "src/heavy_kit.h"    // machine gun and rocket launcher
#include "src/craft.h"        // boats, helicopters, aeroplanes
#include "src/war.h"          // the war: tanks, jets, the score
#include "src/player.h"       // the player, 4965 lines
#include "src/camera.h"       // replay + camera, 2402 lines
#include "src/war_fight.h"    // soldiers and what the war needs of the player
#include "src/block_parts.h"  // furniture of the small map
#include "src/block_front.h"  // what hangs on their walls: awnings, signs, pipes, lamps, fire escapes
#include "src/rubble.h"       // loose pieces of houses as bodies, by Jolt
#include "src/block.h"        // the small map: houses made of pieces, and how they come down
#include "src/grasp.h"        // fingers that close on what they hold
#include "src/viewmodel.h"    // first person: hands and weapons
#include "src/traffic.h"      // traffic, 2115 lines
#include "src/places.h"       // things to find, places to go, 1062 lines
#include "src/interiors.h"    // a room behind every door
#include "src/missions.h"     // missions, 2995 lines
#include "src/street.h"       // what happens in the street by itself
#include "src/ink.h"          // ink, 887 lines
#include "src/hud.h"          // hud, 1493 lines
#include "src/chart.h"        // city plan, 929 lines
#include "src/saves.h"        // saved progress, 375 lines
#include "src/menus.h"        // front end, 923 lines
#include "src/phone.h"
#include "src/game.h"         // game loop + window, 1012 lines
// clang-format on
