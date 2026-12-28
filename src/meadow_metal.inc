// Included by gfx_metal.mm for the Sunny menu option. Draw directly into
// framebuffer zero. Presentation, capture and the two frames in flight stay shared.
namespace Field {
static bool plot=false;
static const char *source =
#include "meadow_shader.inc"
;
struct Model {
  id<MTLBuffer> vertex,index;
  size_t count;
  void load(int kind) {
    std::vector<mesh_Vertex> vs(kind==0?250000:kind==1?960000:2048);
    std::vector<uint32_t> ix(vs.size()*6);
    auto generate=[&]{if(plot && kind<2) return bloodCall<grid_plot_mesh>(kind,vs.data(),vs.size(),ix.data(),ix.size());return bloodCall<grid_meadow_mesh>(kind,vs.data(),vs.size(),ix.data(),ix.size());};
    auto n=generate();
    if(n.code==-3) {
      vs.resize(n.v); ix.resize(n.i); n=generate();
    }
    if(n.code||!n.v||!n.i||n.i%3||n.v>vs.size()||n.i>ix.size()) abort();
    for(size_t j=0;j<n.i;j++) if(ix[j]>=n.v) abort();
    vertex=[dev newBufferWithBytes:vs.data() length:n.v*sizeof(mesh_Vertex) options:MTLResourceStorageModeShared];
    index=[dev newBufferWithBytes:ix.data() length:n.i*4 options:MTLResourceStorageModeShared];
    count=n.i;
  }
  void draw(id<MTLRenderCommandEncoder> e,size_t instances=1) {
    [e setVertexBuffer:vertex offset:0 atIndex:0];
    [e drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:count indexType:MTLIndexTypeUInt32 indexBuffer:index indexBufferOffset:0 instanceCount:instances];
  }
};
static bool baked=false;
static Model land,trees,plant[15];
static constexpr int tiles=48*48;
static mesh_MeadowRun runs[tiles][5];
static std::vector<mesh_MeadowRoot> field;
static void scatter() {
  field.reserve(1700000);
  mesh_MeadowRoot tmp[2700];
  for(int j=0;j<tiles;j++) {
    auto n=plot ? bloodCall<grid_plot_tile>(j%48-24,j/48-24,tmp,2700,runs[j],5) : bloodCall<grid_meadow_tile>(j%48-24,j/48-24,tmp,2700,runs[j],5);
    if(n>2700) abort();
    for(auto &r:runs[j]) {
      if(r.start+r.count>n) abort();
      r.start+=field.size();
    }
    field.insert(field.end(),tmp,tmp+n);
  }
  fprintf(stderr,"%zu persistent roots\n",field.size());
}
static void foliage(id<MTLRenderCommandEncoder> e,const mesh_MeadowWalk &eye,bool shade=false) {
  int levels[tiles];
  bloodCall<grid_meadow_lod>(&eye,shade,levels,tiles);
  // One contiguous instance buffer per model and LOD, no per-root draws.
  for(int k=0;k<15;k++) {
    int lod=k%3,kind=k/3;
    if(shade && lod!=0) continue;
    size_t n=0;
    for(int j=0;j<tiles;j++) if(levels[j]==lod) n+=runs[j][kind].count;
    if(!n) continue;
    id<MTLBuffer> buf;
    size_t offset;
    auto ptr=stream(n*sizeof(mesh_MeadowRoot),buf,offset);
    for(int j=0;j<tiles;j++) if(levels[j]==lod) {
      auto r=runs[j][kind];
      size_t size=r.count*sizeof(mesh_MeadowRoot);
      memcpy(ptr,field.data()+r.start,size);
      ptr+=size;
    }
    [e setVertexBuffer:buf offset:offset atIndex:2];
    plant[k].draw(e,n);
  }
}
static id<MTLTexture> depth,colour,leaves,grit,canopyShade,movingShade,bladeShade,scene,distanceMap;
static id<MTLRenderPipelineState> ground,wood,sky,green,forestMap,grassMap,lens;
static std::atomic<uint64_t> completed[FLIGHT];
static id<MTLDepthStencilState> z;
static id<MTLLibrary> lib;
static int samples=4;
static id<MTLRenderPipelineState> pipeline(NSString *vs,NSString *fs,bool cut=false,bool shadow=false,bool post=false) {
  MTLRenderPipelineDescriptor *d=[MTLRenderPipelineDescriptor new];
  d.vertexFunction=[lib newFunctionWithName:vs];
  if(fs) d.fragmentFunction=[lib newFunctionWithName:fs];
  if(!shadow) d.colorAttachments[0].pixelFormat=post?MTLPixelFormatRGBA8Unorm:MTLPixelFormatRGBA16Float;
  if(!post) d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
  d.rasterSampleCount=shadow||post?1:samples;
  d.alphaToCoverageEnabled=cut;
  NSError *err=nil;
  auto p=[dev newRenderPipelineStateWithDescriptor:d error:&err];
  if(!p) { NSLog(@"%@",err); exit(2); }
  return p;
}
struct Camera {
  float x,y,z,t;
  float sy,cy,sp,cp;
  float vp[16],ivp[16],light[16],outputInfo[4];
};
static Camera current;
static id<MTLTexture> dummy;
}
static void FieldFinish(const Field::Camera &cam,id<MTLTexture> fb,id<MTLTexture> scene,id<MTLTexture> distanceMap,float height) {
  using namespace Field;
  auto film=[MTLRenderPassDescriptor new];
  film.colorAttachments[0].texture=fb;
  film.colorAttachments[0].loadAction=MTLLoadActionDontCare;
  film.colorAttachments[0].storeAction=MTLStoreActionStore;
  auto finish=[cb renderCommandEncoderWithDescriptor:film];
  [finish setRenderPipelineState:lens];
  [finish setVertexBytes:&cam length:sizeof cam atIndex:1];
  [finish setFragmentTexture:canopyShade atIndex:2];
  [finish setFragmentTexture:movingShade atIndex:4];
  [finish setFragmentBytes:&cam length:sizeof cam atIndex:1];
  [finish setFragmentTexture:scene atIndex:0];
  [finish setFragmentTexture:distanceMap atIndex:1];
  [finish setFragmentBytes:&height length:sizeof(float) atIndex:0];
  [finish drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  [finish endEncoding];
}
void meadowFinish(GLuint colour,GLuint depth,float nearZ,float fade) {
  flushClears(); closePass(); need();
  Field::current.outputInfo[2]=nearZ;
  Field::current.outputInfo[3]=fade;
  FieldFinish(Field::current,texs[fbos[0].col].t,texs[colour].t,texs[depth].t,1.6f);
}
// gfxPresent waits for the slot that will be reused next. Its preceding
// command buffer has completed even when the most recent one is still in flight.
uint64_t meadowCompleted() { return Field::completed[turn]; }
void meadowInit(GLuint atlas,GLuint earth,int grade,bool uncapped,int gameSamples) {
  using namespace Field;
  if(grade!=3) abort();
  plot=gameSamples>0; samples=plot?gameSamples:4;
  if(uncapped) layer.displaySyncEnabled=NO;
  fprintf(stderr,"%s   Metal MSAA %dx, display sync %d\n",dev.name.UTF8String,samples,layer.displaySyncEnabled);
  NSError *err=nil;
  lib=[dev newLibraryWithSource:[NSString stringWithUTF8String:source] options:nil error:&err];
  if(!lib) { NSLog(@"%@",err); exit(2); }
  leaves=texs[atlas].t; grit=texs[earth].t;
  forestMap=pipeline(@"treeLight",@"treeCut",false,true);
  grassMap=pipeline(@"grassLight",nil,false,true);
  canopyShade=newTex(MTLPixelFormatDepth32Float,8192,4096,1,1,1,MTLTextureType2D,true);
  movingShade=newTex(MTLPixelFormatDepth32Float,4096,1536,1,1,1,MTLTextureType2D,true);
  bladeShade=newTex(MTLPixelFormatDepth32Float,2048,1024,1,1,1,MTLTextureType2D,true);
  if(!plot) dummy=newTex(MTLPixelFormatDepth32Float,1,1,2,1,1,MTLTextureType2DArray,true);
  lens=pipeline(@"skyVS",@"lensPS",false,false,true);
  if(!plot) scene=newTex(MTLPixelFormatRGBA16Float,1920,1080,1,1,1,MTLTextureType2D,true);
  if(!plot) distanceMap=newTex(MTLPixelFormatDepth32Float,1920,1080,1,1,1,MTLTextureType2D,true);
  ground=pipeline(@"world",@"floorPS");
  wood=pipeline(@"world",@"treePS",true);
  green=pipeline(@"grow",@"leafPS");
  sky=pipeline(@"skyVS",@"skyPS");
  MTLDepthStencilDescriptor *desc=[MTLDepthStencilDescriptor new];
  desc.depthCompareFunction=MTLCompareFunctionLessEqual;
  desc.depthWriteEnabled=YES;
  z=[dev newDepthStencilStateWithDescriptor:desc];
  if(!plot) depth=newTex(MTLPixelFormatDepth32Float,1920,1080,1,1,samples,MTLTextureType2DMultisample,true);
  if(!plot) colour=newTex(MTLPixelFormatRGBA16Float,1920,1080,1,1,samples,MTLTextureType2DMultisample,true);
  land.load(0); trees.load(1);
  for(int i=0;i<15;i++) plant[i].load(i+2);
  scatter();
}
void meadowDraw(const mesh_MeadowWalk &w,float time,const float *vp,const float *ivp,GLuint shadow,const float *light) {
  using namespace Field;
  flushClears(plot ? S.draw : ~0u); closePass(); need();
  auto fb=texs[fbos[0].col].t;
  if(!plot && (fb.width!=1920||fb.height!=1080)) abort();
  Camera cam{w.p.x,w.p.y,w.p.z,time,sinf(w.yaw),cosf(w.yaw),sinf(w.pitch),cosf(w.pitch),{},{},{},{0,0,.032f,1}};
  if(plot) {
    cam.outputInfo[0]=fb.width; cam.outputInfo[1]=fb.height;
    memcpy(cam.light,light,sizeof cam.light);
    memcpy(cam.vp,vp,sizeof cam.vp);
    memcpy(cam.ivp,ivp,sizeof cam.ivp);
  }
  // One profile per frame, shared by the visible pass and the plants' shadows.
  static_assert(sizeof(mesh_MeadowWind)==2*sizeof(float));
  constexpr size_t count=2049;
  size_t windOffset;
  id<MTLBuffer> windBuffer;
  auto samplesOut=(mesh_MeadowWind *)stream(count*sizeof(mesh_MeadowWind),windBuffer,windOffset);
  bloodCall<grid_meadow_wind>(time,samplesOut,count);
  auto cast=[&](id<MTLTexture> target) {
    const bool forest=target!=bladeShade;
    auto pass=[MTLRenderPassDescriptor new];
    pass.depthAttachment.texture=target;
    pass.depthAttachment.loadAction=MTLLoadActionClear;
    pass.depthAttachment.storeAction=MTLStoreActionStore;
    pass.depthAttachment.clearDepth=1;
    auto e=[cb renderCommandEncoderWithDescriptor:pass];
    [e setDepthStencilState:z];
    [e setVertexBytes:&cam length:sizeof cam atIndex:1];
    [e setVertexBuffer:windBuffer offset:windOffset atIndex:3];
    [e setRenderPipelineState:forest?forestMap:grassMap];
    if(forest) {
      // The moving crop has exactly the same sun-space texel grid as
      // the full map, including the half texel at its sample centres.
      float scale[2]={8192.f/target.width,4096.f/target.height};
      [e setVertexBytes:scale length:sizeof scale atIndex:2];
      [e setFragmentTexture:leaves atIndex:0];
      trees.draw(e);
    } else {
      foliage(e,w,true);
    }
    [e endEncoding];
  };

  if(!baked) { cast(canopyShade); baked=true; }
  cast(movingShade);
  cast(bladeShade);
  id<MTLRenderCommandEncoder> e;
  if(plot) {
    // All actors use this same multisample depth buffer, including the blades.
    beginPass(S.draw,true);
    e=enc;
  } else {
    auto p=[MTLRenderPassDescriptor new];
    p.colorAttachments[0].texture=colour;
    p.colorAttachments[0].resolveTexture=scene;
    p.colorAttachments[0].loadAction=MTLLoadActionDontCare;
    p.colorAttachments[0].storeAction=MTLStoreActionMultisampleResolve;
    p.depthAttachment.texture=depth;
    p.depthAttachment.loadAction=MTLLoadActionClear;
    p.depthAttachment.storeAction=MTLStoreActionMultisampleResolve;
    p.depthAttachment.resolveTexture=distanceMap;
    p.depthAttachment.depthResolveFilter=MTLMultisampleDepthResolveFilterSample0;
    p.depthAttachment.clearDepth=1;
    e=[cb renderCommandEncoderWithDescriptor:p];
  }
  [e setDepthStencilState:z];
  [e setVertexBytes:&cam length:sizeof cam atIndex:1];
  [e setFragmentBytes:&cam length:sizeof cam atIndex:1];
  [e setFragmentTexture:leaves atIndex:0];
  [e setFragmentTexture:canopyShade atIndex:1];
  [e setFragmentTexture:bladeShade atIndex:2];
  [e setFragmentTexture:grit atIndex:3];
  [e setFragmentTexture:movingShade atIndex:4];
  [e setVertexBuffer:windBuffer offset:windOffset atIndex:3];
  [e setFragmentTexture:(plot ? texs[shadow].t : dummy) atIndex:5];
  [e setRenderPipelineState:ground]; land.draw(e);
  [e setRenderPipelineState:wood]; trees.draw(e);
  [e setRenderPipelineState:green]; foliage(e,w);
  [e setRenderPipelineState:sky]; [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  if(plot) {
    current=cam;
    told=Told();
    uniDirty=genDirty=true;
    return;
  }
  [e endEncoding];
  FieldFinish(cam,fb,scene,distanceMap,w.height);
  const int slot=turn;
  [cb addCompletedHandler:^(id<MTLCommandBuffer> b){
    gpuMs=(b.GPUEndTime-b.GPUStartTime)*1000;
    completed[slot]=uint64_t(b.GPUEndTime*1e6);
  }];
}
