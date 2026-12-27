#pragma once
#include <algorithm>
#include <cstring>

// The scene target is scaled uniformly from the NSView's physical pixels.
// Cap both axes, including 16:10 Retina and ultrawide windows.
inline float pierSceneScale(int w, int h, int quality, const char *mode) {
  const float limit = std::min(3840.f/std::max(1,w),2160.f/std::max(1,h));
  const bool native = mode && !std::strcmp(mode,"native");
  const bool ultra = quality >= 3 || (mode && !std::strcmp(mode,"4k"));
  const float requested = native ? 1.f : (ultra ? 2.f : 4.f/3.f);
  return std::min(requested,limit);
}
