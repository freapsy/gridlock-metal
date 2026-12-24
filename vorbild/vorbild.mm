// vorbild SCENE.metal bake FOLDER FIRST 0|1: the brick wall (0) or the asphalt (1) as a pair of pictures for the game, fine_FIRST and the next (see tools/surfaces.py)
// vorbild SCENE.metal OUT.png WIDTH HEIGHT SAMPLES [ex,ey,ez,ax,ay,az,zoom]: traces one scene written in code into a photograph
#import <Foundation/Foundation.h>
#import <ImageIO/ImageIO.h>
#import <Metal/Metal.h>
#include <vector>
struct Cam { float eye[4], at[4]; uint32_t w, h, frame, pad; };
static bool jpeg(NSString *path, const std::vector<uint8_t> &px, int n, double q) {
  CGColorSpaceRef cs = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
  CGContextRef g = CGBitmapContextCreate((void *)px.data(), n, n, 8, n * 4, cs, kCGImageAlphaNoneSkipLast);
  CGImageDestinationRef f = CGImageDestinationCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:path], CFSTR("public.jpeg"), 1, nil);
  CGImageDestinationAddImage(f, CGBitmapContextCreateImage(g), (__bridge CFDictionaryRef) @{(id)kCGImageDestinationLossyCompressionQuality : @(q)});
  return CGImageDestinationFinalize(f);
}
static int bake(id<MTLDevice> d, NSString *src, NSString *folder, int first, uint32_t which) {
  const uint32_t N = 2048;
  NSError *e = nil;
  id<MTLLibrary> lib = [d newLibraryWithSource:[@"#define BAKE 1\n" stringByAppendingString:src] options:nil error:&e];
  id<MTLComputePipelineState> p = lib ? [d newComputePipelineStateWithFunction:[lib newFunctionWithName:@"bake"] error:&e] : nil;
  if (!p) return fprintf(stderr, "%s\n", e.localizedDescription.UTF8String), 1;
  MTLTextureDescriptor *t = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA32Float width:N height:N mipmapped:NO];
  t.usage = MTLTextureUsageShaderWrite;
  id<MTLTexture> o[2] = {[d newTextureWithDescriptor:t], [d newTextureWithDescriptor:t]};
  Cam c = {{0}, {0}, N, N, 0, which};
  id<MTLCommandBuffer> b = [[d newCommandQueue] commandBuffer];
  id<MTLComputeCommandEncoder> k = [b computeCommandEncoder];
  [k setComputePipelineState:p];
  [k setTexture:o[0] atIndex:0];
  [k setTexture:o[1] atIndex:1];
  [k setBytes:&c length:sizeof c atIndex:0];
  [k dispatchThreads:MTLSizeMake(N, N, 1) threadsPerThreadgroup:MTLSizeMake(8, 8, 1)];
  [k endEncoding];
  [b commit];
  [b waitUntilCompleted];
  if (b.error) return fprintf(stderr, "%s\n", b.error.localizedDescription.UTF8String), 1;
  for (int i = 0; i < 2; i++) {
    std::vector<float> f(N * N * 4);
    [o[i] getBytes:f.data() bytesPerRow:N * 16 fromRegion:MTLRegionMake2D(0, 0, N, N) mipmapLevel:0];
    double mean = 0;
    for (size_t j = 0; j < f.size(); j += 4) mean += f[j + 1] / (N * N);
    std::vector<uint8_t> x(N * N * 4), y(N * N * 4);
    auto b8 = [](float v) { return (uint8_t)(fminf(fmaxf(v, 0), 1) * 255 + .5f); };
    for (size_t j = 0; j < f.size(); j += 4) {
      for (int m = 0; m < 3; m++) x[j + m] = i == 0 ? b8(powf(f[j + m] / (float)mean * .2f, 1 / 2.2f)) : m < 2 ? b8(f[j + m] / sqrtf(1 + f[j] * f[j] + f[j + 1] * f[j + 1]) * .5f + .5f) : b8(f[j + 2]);
      y[j] = y[j + 1] = y[j + 2] = b8(f[j + 3]);
    }
    if (!jpeg([folder stringByAppendingFormat:@"/fine_%02d.jpg", first + i], x, N, .93) || !jpeg([folder stringByAppendingFormat:@"/fine_%02da.jpg", first + i], y, N, .9)) return 1;
  }
  return 0;
}
int main(int n, char **a) {
  @autoreleasepool {
    if (n < 6) return fprintf(stderr, "vorbild SCENE.metal OUT.png WIDTH HEIGHT SAMPLES [eye,at,zoom]\n"), 2;
    if (!strcmp(a[2], "bake"))
      return bake(MTLCreateSystemDefaultDevice(), [NSString stringWithContentsOfFile:@(a[1]) encoding:NSUTF8StringEncoding error:nil], @(a[3]), atoi(a[4]), atoi(a[5]));
    const uint32_t W = atoi(a[3]), H = atoi(a[4]), N = atoi(a[5]);
    float v[7] = {2.35f, 1.42f, 5.1f, -.02f, .80f, .5f, .80f};
    if (n > 6) sscanf(a[6], "%f,%f,%f,%f,%f,%f,%f", v, v + 1, v + 2, v + 3, v + 4, v + 5, v + 6);
    Cam c = {{v[0], v[1], v[2], v[6]}, {v[3], v[4], v[5], 0}, W, H, 0, 0};
    c.at[3] = sqrtf(powf(v[0] - v[3], 2) + powf(v[1] - v[4], 2) + powf(v[2] - v[5], 2)) * .92f;
    NSError *e = nil;
    id<MTLDevice> d = MTLCreateSystemDefaultDevice();
    NSString *src = [NSString stringWithContentsOfFile:@(a[1]) encoding:NSUTF8StringEncoding error:&e];
    id<MTLLibrary> lib = src ? [d newLibraryWithSource:src options:nil error:&e] : nil;
    if (!lib) return fprintf(stderr, "%s\n", e.localizedDescription.UTF8String), 1;
    id<MTLComputePipelineState> tr = [d newComputePipelineStateWithFunction:[lib newFunctionWithName:@"trace"] error:&e], dv = [d newComputePipelineStateWithFunction:[lib newFunctionWithName:@"develop"] error:&e];
    if (!tr || !dv) return fprintf(stderr, "%s\n", e.localizedDescription.UTF8String), 1;
    MTLTextureDescriptor *t = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA32Float width:W height:H mipmapped:NO];
    t.usage = MTLTextureUsageShaderRead | MTLTextureUsageShaderWrite;
    id<MTLTexture> acc = [d newTextureWithDescriptor:t];
    t.pixelFormat = MTLPixelFormatRGBA8Unorm;
    id<MTLTexture> out = [d newTextureWithDescriptor:t];
    id<MTLCommandQueue> q = [d newCommandQueue];
    const double t0 = CFAbsoluteTimeGetCurrent();
    for (uint32_t i = 0; i <= N; i++) @autoreleasepool {
        id<MTLCommandBuffer> b = [q commandBuffer];
        id<MTLComputeCommandEncoder> k = [b computeCommandEncoder];
        c.frame = i;
        [k setComputePipelineState:i < N ? tr : dv];
        [k setTexture:acc atIndex:0];
        [k setTexture:out atIndex:1];
        [k setBytes:&c length:sizeof c atIndex:0];
        [k dispatchThreads:MTLSizeMake(W, H, 1) threadsPerThreadgroup:MTLSizeMake(8, 8, 1)];
        [k endEncoding];
        [b commit];
        [b waitUntilCompleted];
        if (b.error) return fprintf(stderr, "%s\n", b.error.localizedDescription.UTF8String), 1;
      }
    std::vector<uint8_t> px(W * H * 4);
    [out getBytes:px.data() bytesPerRow:W * 4 fromRegion:MTLRegionMake2D(0, 0, W, H) mipmapLevel:0];
    CGColorSpaceRef cs = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    CGContextRef g = CGBitmapContextCreate(px.data(), W, H, 8, W * 4, cs, kCGImageAlphaNoneSkipLast);
    CGImageDestinationRef f = CGImageDestinationCreateWithURL((__bridge CFURLRef)[NSURL fileURLWithPath:@(a[2])], CFSTR("public.png"), 1, nil);
    CGImageDestinationAddImage(f, CGBitmapContextCreateImage(g), nil);
    if (!CGImageDestinationFinalize(f)) return fprintf(stderr, "cannot write %s\n", a[2]), 1;
    printf("%u x %u, %u samples, %.1f s\n", W, H, N, CFAbsoluteTimeGetCurrent() - t0);
  }
}
