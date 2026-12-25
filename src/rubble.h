// Loose pieces of houses as real bodies that touch, wedge and slide on each other. Backed by Jolt Physics (MIT, third_party/jolt) in rubble.cpp.
#pragma once
struct RubbleHit { int home, piece; float mass, speed; };  // something fell on a piece of house that still stands
void rubbleReset(float cx, float ground, float cz, float hx, float hz);
void rubbleSlab(const float c[3], const float h[3]);                                 // foundation of a house
void rubbleWall(int home, int piece, const float c[3], const float h[3]);            // a piece that stands
void rubbleGone(int home, int piece);                                                // it does not any more; what leaned on it wakes up
void rubbleReady();                                                                  // after the walls are in
void rubbleBit(int slot, const float c[3], const float q[4], const float h[3], float mass, const float v[3], const float w[3]);
void rubbleDrop(int slot);
void rubbleHinge(int slot, const float at[3], const float shut[3], const float now[3], int way);  // hangs a loose piece on an upright hinge: shut, now: where the leaf points; way: +1 or -1, the side it opens to
void rubbleUnhinge(int slot);
bool rubbleHung(int slot);                                                           // still on its hinge: a hard blow tears it off
void rubbleTap(int slot, const float at[3], const float push[3]);                    // a blow in newton seconds
bool rubbleRead(int slot, float c[3], float q[4], float v[3], float w[3]);           // false: it lies still
void rubbleMover(int id, const float c[3], const float q[4], const float h[3], float dt);  // a car or a person: pushes and carries, is not pushed
void rubbleNoMover(int id);
void rubblePush(const float at[3], float radius, float speed);                       // a blast among what already lies there
int rubbleStep(float dt, RubbleHit *hits, int most);
