constexpr int W=1920,H=1080;
using TX=id<MTLTexture>;
using CS=id<MTLComputePipelineState>;
using Buf=id<MTLBuffer>;
id<MTLDevice> dev;
id<MTLCommandQueue> cq;
id<MTLRenderPipelineState> pipeline,castShade;
TX occlusion[2],resolve,ms,neg;
int samples=1;
constexpr int lightRes=2048;
CS air;

id<MTLDepthStencilState> depthTest;
CS direct,post;
TX lit,depth,sharp,bloom,veil;
MPSImageGaussianBlur *blur,*scatter;
Buf vertices,indices,raw;
void error(NSError*e){if(e){NSLog(@"%@",e);exit(3);}}
void init(){
 dev=MTLCreateSystemDefaultDevice();if(!dev)exit(4);cq=[dev newCommandQueue];NSError*e=nil;
 auto src=[NSString stringWithContentsOfFile:@"src/fire.metal" encoding:NSUTF8StringEncoding error:&e];error(e);
 auto lib=[dev newLibraryWithSource:src options:nil error:&e];if(!lib)error(e);

 samples=[dev supportsTextureSampleCount:4]&&!getenv("HUX_PREVIEW")?4:1;
 auto sm=[MTLRenderPipelineDescriptor new];sm.vertexFunction=[lib newFunctionWithName:@"umbra"];sm.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
 castShade=[dev newRenderPipelineStateWithDescriptor:sm error:&e];error(e);
 for(int j=0;j<2;j++){
  auto rt=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float width:lightRes height:lightRes mipmapped:NO];
  rt.storageMode=MTLStorageModePrivate;rt.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
  occlusion[j]=[dev newTextureWithDescriptor:rt];
 }
 auto d=[MTLRenderPipelineDescriptor new];d.rasterSampleCount=samples;d.vertexFunction=[lib newFunctionWithName:@"vs"];d.fragmentFunction=[lib newFunctionWithName:@"fs"];
 d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA16Float;d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
 pipeline=[dev newRenderPipelineStateWithDescriptor:d error:&e];error(e);
 MTLDepthStencilDescriptor *z=[MTLDepthStencilDescriptor new];z.depthCompareFunction=MTLCompareFunctionLess;z.depthWriteEnabled=YES;
 depthTest=[dev newDepthStencilStateWithDescriptor:z];
 auto buf=[](size_t n)->Buf{return [dev newBufferWithLength:n options:MTLResourceStorageModeShared];};
 raw=buf(W*H*4);
 auto tex=[](bool dep=false,bool multi=false)->TX{
  auto o=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:dep?MTLPixelFormatDepth32Float:MTLPixelFormatRGBA16Float width:W height:H mipmapped:NO];
  o.storageMode=MTLStorageModePrivate;
  o.usage=dep?MTLTextureUsageRenderTarget:(MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite|MTLTextureUsageRenderTarget);
  if(multi&&samples>1){
   o.storageMode=MTLStorageModeMemoryless;o.textureType=MTLTextureType2DMultisample;o.sampleCount=samples;o.usage=MTLTextureUsageRenderTarget;
  }
  return [dev newTextureWithDescriptor:o];
 };
 lit=tex();depth=tex(true,true);if(samples>1)ms=tex(false,true);neg=tex();sharp=tex();bloom=tex();veil=tex();
 auto program=[&](NSString*name)->CS{NSError*err=nil;auto fn=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];error(err);return fn;};
 air=program(@"develop");direct=program(@"focus");post=program(@"printShot");
 blur=[[MPSImageGaussianBlur alloc] initWithDevice:dev sigma:12];
 scatter=[[MPSImageGaussianBlur alloc] initWithDevice:dev sigma:46];
 blur.edgeMode=MPSImageEdgeModeClamp;scatter.edgeMode=MPSImageEdgeModeClamp;
}
double expose(float frame){
 T=frame/24.f;seed=13;vert.clear();ix.clear();stage();
 auto upload=[](Buf old,void* p,size_t size)->Buf{
  Buf b=old;if(!b||b.length<size)b=[dev newBufferWithLength:size+size/4 options:MTLResourceStorageModeShared];memcpy(b.contents,p,size);return b;
 };
 vertices=upload(vertices,vert.data(),vert.size()*sizeof(Vertex));indices=upload(indices,ix.data(),ix.size()*4);
 auto cmd=[cq commandBuffer];
 for(int j=0;j<2;j++){
  auto dp=[MTLRenderPassDescriptor renderPassDescriptor];
  dp.depthAttachment.texture=occlusion[j];dp.depthAttachment.loadAction=MTLLoadActionClear;dp.depthAttachment.clearDepth=1;dp.depthAttachment.storeAction=MTLStoreActionStore;
  auto sp=[cmd renderCommandEncoderWithDescriptor:dp];[sp setRenderPipelineState:castShade];[sp setDepthStencilState:depthTest];
  [sp setVertexBuffer:vertices offset:0 atIndex:0];[sp setVertexBytes:&j length:4 atIndex:1];
  [sp drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:ix.size() indexType:MTLIndexTypeUInt32 indexBuffer:indices indexBufferOffset:0];
  [sp endEncoding];
 }
 auto rp=[MTLRenderPassDescriptor renderPassDescriptor];
 auto c=rp.colorAttachments[0];c.texture=samples>1?ms:lit;c.loadAction=MTLLoadActionClear;c.clearColor=MTLClearColorMake(.33,.49,.61,2000);c.storeAction=MTLStoreActionStore;
 if(samples>1){c.resolveTexture=lit;c.storeAction=MTLStoreActionMultisampleResolve;}
 rp.depthAttachment.texture=depth;rp.depthAttachment.loadAction=MTLLoadActionClear;rp.depthAttachment.clearDepth=1;rp.depthAttachment.storeAction=MTLStoreActionDontCare;
 auto pass=[cmd renderCommandEncoderWithDescriptor:rp];
 [pass setRenderPipelineState:pipeline];[pass setDepthStencilState:depthTest];
 [pass setVertexBuffer:vertices offset:0 atIndex:0];[pass setVertexBytes:&lens length:sizeof(lens) atIndex:1];[pass setFragmentBytes:&lens length:sizeof(lens) atIndex:1];
 [pass setFragmentTexture:occlusion[0] atIndex:0];[pass setFragmentTexture:occlusion[1] atIndex:1];
 [pass drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:ix.size() indexType:MTLIndexTypeUInt32 indexBuffer:indices indexBufferOffset:0];
 [pass endEncoding];
 auto compute=[&](CS f){
  auto o=[cmd computeCommandEncoder];[o setComputePipelineState:f];[o setBytes:&lens length:sizeof(lens) atIndex:0];
  [o setTexture:lit atIndex:0];[o setTexture:sharp atIndex:1];[o setTexture:bloom atIndex:2];[o setTexture:veil atIndex:3];[o setTexture:neg atIndex:4];
  [o setBuffer:raw offset:0 atIndex:1];[o dispatchThreads:MTLSizeMake(W,H,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[o endEncoding];
 };
 compute(air);compute(direct);
 [blur encodeToCommandBuffer:cmd sourceTexture:sharp destinationTexture:bloom];
 [scatter encodeToCommandBuffer:cmd sourceTexture:bloom destinationTexture:veil];
 compute(post);
 [cmd commit];[cmd waitUntilCompleted];error(cmd.error);return cmd.GPUEndTime-cmd.GPUStartTime;
}
// Close the shutter at a cut. For fast arms, head turns and pouring, sample
// independent subframe poses instead of interpolating the completed images.
double shutter(int frame){
 bool fast=(frame>=1201&&frame<=1249)||(frame>1254&&frame<1369)||(frame>1370&&frame<1517)||(frame>1518&&frame<1614);
 bool cut=false;
 for(int f:{1116,1158,1200,1254,1291,1322,1370,1400,1440,1472,1518,1562,1614,1656})cut|=frame==f||frame==f-1;
 if(!fast||cut||getenv("HUX_PREVIEW"))return expose(frame);
 const int count=(frame>=1419&&frame<1506)?5:3;
 const float sh=frame>=1419&&frame<1506?.36f:.39f;
 static vector<uint16_t> pix(W*H*4);
 double time=0.;
 for(int i=0;i<count;i++)@autoreleasepool{
  double dt=expose(frame+sh*((i+.5f)/count-.5f));
  time+=dt;
  auto a=(unsigned char*)raw.contents;
  if(!i)for(size_t k=0;k<pix.size();k++)pix[k]=a[k];
  else if(i==count-1)for(size_t k=0;k<pix.size();k++)a[k]=(pix[k]+a[k]+count/2)/count;
  else for(size_t k=0;k<pix.size();k++)pix[k]+=a[k];
  if(i+1<count)this_thread::sleep_for(chrono::duration<double>(dt*.68));
 }
 return time/count;
}
int main(int argc,char**argv){@autoreleasepool{
 init();
 bool movie=argc==4&&!strcmp(argv[1],"run");int start=movie?atoi(argv[2]):1,end=movie?atoi(argv[3]):argc;
 for(int i=start;i<end;i++)@autoreleasepool{
  int f=movie?i:lround(atof(argv[i])*24);
  double sec=shutter(f);
  if(movie){if(fwrite(raw.contents,4,W*H,stdout)!=W*H)return 8;}
  else{
   char p[190];snprintf(p,sizeof(p),"build/f%04d.png",f);
   png_image a={};a.version=PNG_IMAGE_VERSION;a.width=W;a.height=H;a.format=PNG_FORMAT_RGBA;a.flags=PNG_IMAGE_FLAG_FAST;
   if(!png_image_write_to_file(&a,p,0,raw.contents,0,nullptr))return 9;
  }
  if(!movie||i%48==0)fprintf(stderr,"frame %d | %zu k Tris | %.1f ms GPU\n",f,ix.size()/3000,sec*1000);
  this_thread::sleep_for(chrono::duration<double>(max(.016,sec)));
 }
}}
