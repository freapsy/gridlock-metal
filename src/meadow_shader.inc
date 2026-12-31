R"MSL(
#include <metal_stdlib>
using namespace metal;

struct C { float4 eye; float sy,cy,sp,cp; float4x4 vp,ivp,light; float4 outputInfo; };
struct V { packed_float3 p,n; float2 uv; uchar4 col,m; };
struct Out { float4 clip [[position]]; float3 p,n,col; float2 uv [[centroid_perspective]]; float mat,param; };
constant float3 sun=float3(0.35,0.184,0.9185010);
constant float2 aperture=float2(.87,.489375);
float hash(float2 p) {
  float3 q=fract(p.xyx*float3(.1031,.103,.0973));
  q+=dot(q,q.yzx+33.33);
  return fract((q.x+q.y)*q.z);
}
float noise(float2 p) {
  float2 i=floor(p),a=fract(p);
  a=a*a*(3.-2.*a);
  return mix(mix(hash(i),hash(i+float2(1,0)),a.x),mix(hash(i+float2(0,1)),hash(i+1.),a.x),a.y);
}
float fbm(float2 p) {
  return noise(p)*.48+noise(p*2.08)*.26+noise(p*4.3)*.14+noise(p*9.1)*.08+noise(p*19.)*.04;
}
float4 project(float3 d,constant C &c) {
  if(c.outputInfo.x>.5) {
    float4 p=c.vp*float4(d,1);
    return float4(p.x,-p.y,(p.z+p.w)*.5,p.w);
  }
  float f=d.x*c.sy+d.z*c.cy;
  float z=f*c.cp+d.y*c.sp;
  return float4(float2(d.x*c.cy-d.z*c.sy,f*c.sp-d.y*c.cp)/aperture,z-.032,z);
}
float3 haze(float3 rgb,float3 d) {
  float r=length(d)-150.;
  if(r<=0.) return rgb;
  float s=saturate(dot(normalize(d),sun));
  float veil=1.-exp(-r*(.00195+.00082*s*s));
  float3 air=mix(float3(.48,.65,.82),float3(.68,.75,.83),s*s*s);
  return mix(rgb,air,veil)+float3(.114,.071,.032)*pow(s,28.)*smoothstep(0.,92.,r);
}
struct Sky { float4 pos [[position]]; float3 ray; };
vertex Sky skyVS(uint i [[vertex_id]],constant C &c [[buffer(1)]]) {
  float2 k=float2((i<<1)&2,i&2)*2.-1.;
  if(c.outputInfo.x>.5) {
    float4 r=c.ivp*float4(k.x,-k.y,1,1);
    return {float4(k,1,1),r.xyz};
  }
  float2 v=k*aperture;
  float z=c.cp+v.y*c.sp;
  return {float4(k,1,1),float3(c.cy*v.x+z*c.sy,c.sp-v.y*c.cp,z*c.cy-c.sy*v.x)};
}
fragment float4 skyPS(Sky o [[stage_in]]) {
  float3 d=normalize(o.ray);
  float e=max(d.y,0.),s=saturate(dot(d,sun));
  float3 rim=mix(float3(.48,.66,.85),float3(.73,.76,.82),pow(s,5.));
  float3 h=mix(rim,float3(.224,.437,.676),1.-exp(-e*5.7));
  float2 p=d.xz/(e+.119)*float2(1.38,1.23);
  p=float2(.89*p.x+.48*p.y,-.48*p.x+.89*p.y);
  p+=float2(noise(p*2.7),noise(p*2.4-11.))*.19;
  float wisps=fbm(p*float2(2.6,3.8)+float2(12.,7.));
  float cloud=fbm(p*1.63+wisps*.51)*.80+wisps*.2;
  float mask=smoothstep(.45,.755,cloud+.041*(fbm(p*14.+wisps)-.5));
  float3 light=mix(float3(.96,.976,1.),float3(1.2,.96,.754),pow(s,6.));
  float3 dim=mix(float3(.55,.65,.79),float3(.85,.76,.74),s*s*s);
  h=mix(h,mix(light,dim,smoothstep(.55,.81,cloud)),mask*.77);
  h+=float3(.128,.078,.042)*pow(s,20.)+float3(.73,.385,.134)*pow(s,490.);
  float disc=length(d-sun);
  h+=float3(5.1,4.0,2.3)*(1.-smoothstep(.007,.009,disc));
  return float4(h,1);
}
float2 windAt(device const float2 *wind,float delay) {
  float pos=clamp(1024.-delay*32.,0.,2047.99);
  uint j=uint(pos);
  return mix(wind[j],wind[j+1],fract(pos));
}
// The same world-space displacement drives both the canopy and its silhouette
// in the light pass. Lower leaves hinge at their petioles. Wood stays rigid.
float3 crownPosition(V a,float t,device const float2 *wind,thread float3 &normal) {
  float3 p=a.p;
  if(a.m.x!=9 && a.m.x!=12) return p;
  float delay=dot(p.xz-float2(1.5,-20.),float2(.163,.035))+.24-.031*p.y
              +.114*sin(dot(p.xz,float2(.61,.96)));
  float2 gust=windAt(wind,delay);
  float phase=dot(p,float3(1.91,2.4,.74));
  float sway=sin(.91*p.x+.37*p.z-t*1.42);
  float flutter=sin(5.*p.y+3.1*p.z-t*3.4)+gust.x*sin(phase*3.1-t*12.);
  float hinge=a.m.x==9?a.uv.y:1.;
  float flex=hinge*(a.m.x==9?.057:.116);
  p.xz+=flex*(gust*(1.+.21*sin(phase-t*4.))+.18*float2(sway,.4*sway));
  p.y+=hinge*(.008*flutter+.023*gust.x*sin(phase-3.4*t));
  normal=normalize(normal+float3(-.14,.19,.09)*flutter*hinge);
  return p;
}
vertex Out world(uint i [[vertex_id]],device const V *v [[buffer(0)]],constant C &c [[buffer(1)]],
                 device const float2 *wind [[buffer(3)]]) {
  V a=v[i];
  float3 n=a.n;
  float3 p=crownPosition(a,c.eye.w,wind,n);
  return {project(p-c.eye.xyz,c),p,n,float3(a.col.rgb)/255.,a.uv,float(a.m.x),float(a.m.w)};
}
// Fixed sun basis. Snap the small cascade to shadow texels so subpixel
// camera motion does not move the shadows of stationary plants.
float3 lightSpace(float3 p) {
  return float3(dot(p,float3(0.9344556,0,-0.3560796)),dot(p,float3(-0.0655186,0.9829262,-0.1719398)),dot(p,sun));
}
float3 wide(float3 p) {
  float3 l=lightSpace(p);
  return float3(l.x/124.,(l.y-6.)/47.,.5-l.z/340.);
}
float3 localLight(float3 p,constant C &c) {
  float3 org=lightSpace(c.eye.xyz-float3(0,1,0));
  float3 l=lightSpace(p);
  return float3((l.xy-round(org.xy*128.)/128.)/float2(8,4),.5-(l.z-org.z)/36.);
}
// Full-size shadows remain stable on the quarry and the distant hedges.
// Only the central 124 x 35.25 m strip contains the moving oak canopies.
float canopy(depth2d<float> crowns,depth2d<float> moving,float2 loc,float z) {
  constexpr sampler ss(coord::normalized,filter::linear,address::clamp_to_edge,compare_func::less_equal);
  float2 uv=(loc-.5)*float2(2.,8./3.)+.5;
  if(all(abs(uv-.5)<.499)) return moving.sample_compare(ss,uv,z);
  return crowns.sample_compare(ss,loc,z);
}
float shade(float3 p,constant C &c,depth2d<float> crowns,depth2d<float> blades,depth2d<float> moving) {
  constexpr sampler ss(coord::normalized,filter::linear,address::clamp_to_edge,compare_func::less_equal);
  float3 u=wide(p);
  // Filter the edges of leaf shadows over the angular extent of the sun.
  float2 loc=u.xy*float2(.5,-.5)+.5;
  float d=canopy(crowns,moving,loc,u.z-.00025)*.36;
  for(int j=0;j<4;j++) {
    float2 tap=(float2(j&1,j>>1)-.5)*2.;
    d+=.16*canopy(crowns,moving,loc+tap*float2(.00019,.00047),u.z-.00025);
  }
  float3 v=localLight(p,c);
  float2 uv=v.xy*float2(.5,-.5)+.5;
  float g=0.;
  for(int j=0;j<4;j++) {
    float2 delta=float2(j&1,j>>1)-.5;
    g+=.25*blades.sample_compare(ss,uv+delta/float2(1750,870),v.z-.00057);
  }
  float k=1.-smoothstep(4.,7.4,length(p.xz-c.eye.xz));
  return mix(1.,d,1.-smoothstep(.88,1.,max(abs(u.x),abs(u.y))))*mix(1.,g,k);
}
vertex Out treeLight(uint i [[vertex_id]],device const V *v [[buffer(0)]],constant C &c [[buffer(1)]],
                     device const float2 *wind [[buffer(3)]],constant float2 &scale [[buffer(2)]]) {
  V a=v[i];
  float3 n=a.n;
  float3 p=crownPosition(a,c.eye.w,wind,n);
  float3 clip=wide(p);
  clip.xy*=scale;
  return {float4(clip,1),p,n,float3(0),a.uv,float(a.m.x),float(a.m.w)};
}
fragment void treeCut(Out o [[stage_in]],texture2d_array<float> atlas [[texture(0)]]) {
  constexpr sampler sm(filter::linear,mip_filter::linear,address::repeat);
  if(o.mat>10.5 && atlas.sample(sm,o.uv,o.param>90.?3:0).a<.45) discard_fragment();
}
// Shared middle shadow cascade from the house, person and car.
float plotLight(float3 p, constant C &c, depth2d_array<float> actors) {
  if(c.outputInfo.x<.5) return 1.;
  float3 q=(c.light*float4(p,1.)).xyz*.5+.5;
  if(any(q<0.)||any(q>1.)) return 1.;
  constexpr sampler sm(coord::normalized,filter::linear,compare_func::less_equal);
  return actors.sample_compare(sm,q.xy,1,q.z-.00015);
}
fragment float4 floorPS(Out o [[stage_in]],depth2d_array<float> actors [[texture(5)]],constant C &c [[buffer(1)]],depth2d<float> crowns [[texture(1)]],
                        depth2d<float> blades [[texture(2)]],texture2d_array<float> soil [[texture(3)]],depth2d<float> moving [[texture(4)]]) {
  constexpr sampler sm(filter::linear,mip_filter::linear,address::repeat,max_anisotropy(4));
  float3 d=o.p-c.eye.xyz;
  float2 p=o.p.xz;
  float range=length(d);
  float near=1.-smoothstep(14.,42.,range);
  float a=fbm(p*2.7),g=fbm(p*31.);
  float b=o.uv.x+.118+(a-.5)*.74+(g-.5)*.33;
  float3 field=mix(float3(.21,.325,.126),float3(.70,.589,.315),o.uv.y);
  float hill=fbm(p*.051);
  field=mix(field,mix(float3(.32,.425,.21),float3(.77,.65,.37),smoothstep(.42,.64,hill)),1.-near);
  field*=.67+.55*a+.18*g;
  float sh=shade(o.p,c,crowns,blades,moving)*plotLight(o.p,c,actors);
  float3 col=field*(.85+1.5*dot(o.n,sun))*(.77+.23*near);
  float2 su=p/1.94;
  float2 sv=float2(.78*su.x+.63*su.y,.78*su.y-.63*su.x)*.69;
  float f=smoothstep(.25,.78,fbm(p*.75));
  float3 albedo=mix(soil.sample(sm,su,0).rgb,soil.sample(sm,sv,0).rgb,f);
  float2 grit=mix(soil.sample(sm,su,1).rg,soil.sample(sm,sv,1).rg,f)-.5;
  float3 n=normalize(o.n+float3(grit.x,0,grit.y)*1.44);
  float wear=smoothstep(-.4,.15,b);
  float wet=smoothstep(.53,.71,fbm(p*float2(1.7,.86))+.28*(g-.5))*(1.-wear);
  float3 path=albedo*float3(1.51,1.24,1.04)*(.67+.56*a+.19*g);
  float rock=noise(p*95.);
  float crumb=smoothstep(.72,.93,rock)*smoothstep(.42,.61,g);
  path=mix(path,float3(.64,.535,.402)*(.64+.46*rock),crumb*.82);
  path*=1.-wet*.61;
  path*=.70+1.17*saturate(dot(n,sun));
  float3 reflected=reflect(sun,normalize(mix(n,o.n,.65)));
  float sheen=pow(saturate(dot(normalize(d),reflected)),19.);
  path+=float3(1.,.79,.57)*wet*sheen*sh*1.25;
  col=mix(col,path,near*(1.-smoothstep(-.144,.075,b)));
  col*=mix(float3(.69,.718,.782),float3(1.04,.98,.90),sh);
  col*=1.-.44*smoothstep(-.26,.22,b)*(1.-smoothstep(4.,24.,range));
  return float4(haze(col,d),1);
}
fragment float4 treePS(Out o [[stage_in]],constant C &c [[buffer(1)]],texture2d_array<float> atlas [[texture(0)]],depth2d<float> crowns [[texture(1)]],
                       texture2d_array<float> soil [[texture(3)]],depth2d<float> moving [[texture(4)]]) {
  constexpr sampler sm(filter::linear,mip_filter::linear,address::repeat);
  float4 leaf=atlas.sample(sm,o.uv,o.param>90.?3:0);
  float3 d=o.p-c.eye.xyz;
  float3 l=wide(o.p);
  float occ=canopy(crowns,moving,l.xy*float2(.5,-.5)+.5,l.z-.0005);
  occ=mix(occ,1.,smoothstep(.86,1.,max(abs(l.x),abs(l.y))));
  float3 n=normalize(o.n);
  float facing=dot(n,sun);
  float back=pow(saturate(dot(normalize(d),sun)),7.);
  // Quarry only. Sample the two existing soil layers in a tilted projection
  // so that crust and crushed aggregate remain resolved on steep faces.
  if(o.mat>5.5 && o.mat<7.5) {
    float3 col=o.col;
    float alpha=1.;
    if(o.mat<6.5) {
      float2 p=o.uv;
      float y=o.p.y;
      float2 rock=float2(o.p.z+.24*o.p.x,o.p.x*.76+y);
      float coarse=fbm(rock*1.17);
      float2 uv=rock*.246+.032*(coarse-.5);
      float2 chips=soil.sample(sm,uv,1).rg-.5;
      float grit=soil.sample(sm,uv,0).g;
      float grain=noise(rock*34.);
      // Broken crust at two physical scales. Derive a slope in the tangent
      // plane from neighbouring fragments and fade subpixel grains at range.
      float2 cell=rock*6.8+1.26*coarse;
      float fissure=abs(noise(cell)-.5);
      float crumb=noise(rock*14.3+.82*coarse);
      float crust=smoothstep(.015,.21,fissure+.14*(crumb-.5));
      float relief=.61*crust+.48*crumb+.34*grain;
      float3 dx=dfdx(o.p),dy=dfdy(o.p);
      float3 u=cross(dy,n),v=cross(n,dx);
      float det=dot(dx,u);
      float3 grad=sign(det)*(u*dfdx(relief)+v*dfdy(relief))/max(abs(det),.0000001);
      n=normalize(n-.027*grad*(1.-smoothstep(38.,123.,length(d))));
      float seam=fbm(float2(o.p.z*.174,y*1.31+o.p.x*.12+coarse*1.25));
      float clay=smoothstep(.57,.76,seam+.25*(coarse-.5)+.19*(crumb-.5));
      clay*=smoothstep(.24,.67,noise(rock*.18));
      col=mix(col,float3(.34,.214,.146),clay*.73);
      col*=.44+.56*coarse+.67*grit+.24*(grain-.5);
      col*=.84+.19*crust+.21*(crumb-.5);
      // Twin crawler impressions curve out of the loading bay. Fade the
      // individual shoe marks before they become narrower than a pixel.
      float z=p.y;
      float track=abs(abs(p.x-2.6*sin(min(z+3.,0.)*.29)) - 1.16);
      float tread=1.-smoothstep(.26,.46,track+.19*(grain-.5));
      float bars=cos(31.*z+track*2.)*(1.-smoothstep(.035,.12,fwidth(z)));
      col*=1.-tread*(.38+.16*bars)*(1.-smoothstep(1.7,2.4,z))*(1.-o.param/255.);
      float under=length(max(abs(p)-float2(1.48,2.1),0.));
      float lip=length(max(abs(p-float2(0,5.48))-float2(.84,.72),0.));
      if(o.param<249.) col*=.31+.69*smoothstep(0.,1.02,min(under,lip));
      float3 bump=float3(.76*chips.y,chips.y,chips.x+.24*chips.y);
      n=normalize(n+1.66*(bump-n*dot(n,bump)));
      float sky=saturate(.49+.51*n.y);
      float diffuse=saturate(dot(n,sun)+.095);
      float sheen=pow(saturate(dot(n,normalize(sun-normalize(d)))),24.);
      col*=float3(.47,.52,.62)*sky+float3(.177,.152,.135)
           +occ*float3(1.32,.81,.39)*(diffuse+.32*sheen);
    } else {
      float2 uv=o.uv;
      float grain=noise(uv*80.);
      float weather=fbm(uv*4.6);
      float stain=fbm(uv*float2(10.,1.43));
      float wear=1.-smoothstep(.05,1.08,o.p.y);
      float paint=smoothstep(.32,.68,col.r);
      float chips=smoothstep(.705,.824,weather+.21*(grain-.5)+.13*(stain-.5));
      float edge=abs(sin(uv.x*62.+uv.y*13.+weather*2.7));
      float scrape=(1.-smoothstep(.012,.14,edge))*smoothstep(.49,.74,stain);
      col=mix(col,float3(.148,.089,.051),paint*(chips*.72+scrape*.34));
      col=mix(col,float3(.42,.313,.205),wear*(.095+.22*weather));
      col*=.63+.36*weather+.22*stain+.19*grain;
      col*=1.-.19*(1.-smoothstep(.1,.8,o.p.y));
      float shine=pow(saturate(dot(normalize(d),reflect(sun,n))),17.);
      float light=saturate(facing+.105);
      col*=float3(.76,.732,.736)*(.84+.43*n.y)+occ*float3(1.15,.85,.52)*light;
      col+=float3(.38,.28,.18)*shine*occ;
      if(o.param>128.) {
        // MSAA coverage lets the real seat, dash and far pillars show through.
        float3 ray=reflect(normalize(d),n);
        float sky=smoothstep(.04,.27,ray.y+.064*noise(ray.xz*26.));
        col=mix(float3(.092,.149,.174),float3(.48,.601,.651),sky)*(.69+.26*weather);
        col+=float3(.22,.174,.098)*light;
        alpha=.53;
      }
    }
    return float4(haze(col,d),alpha);
  }
  occ=mix(occ,.45,smoothstep(52.,124.,length(d)));
  float3 col=o.col;
  float alpha=1.;
  if(o.mat>10.5) {
    alpha=saturate((leaf.a-.31)*2.65);
    float above=saturate(n.y*.48+.52);
    float glow=.34+.72*above+.32*abs(facing)+.81*back;
    float3 direct=float3(.95,.83,.435)*glow*occ;
    float3 ambient=float3(.32,.412,.53)+above*float3(.19,.225,.245);
    col*=(ambient+direct)*(.24+leaf.r*1.21);
    col+=float3(.24,.157,.028)*back*occ*leaf.b;
  } else if(o.mat>9.5) {
    float x=abs(o.uv.x),y=o.uv.y;
    float vein=exp(-x*39.)+.46*pow(.5+.5*cos((y-.117*x)*37.),19.);
    float fleck=noise(o.uv*float2(12.,32.));
    col*=(.73+.39*fleck+.22*vein)*(.67+.97*occ*saturate(facing+.2));
  } else if(o.mat>8.5) {
    float x=abs(o.uv.x),y=o.uv.y;
    float vein=exp(-x*58.)+.47*pow(.5+.5*cos((y-.21*x)*37.),17.);
    float edge=smoothstep(.86,1.,x);
    float translucency=saturate(abs(facing)*.86+.44);
    col*=float3(.338,.405,.41)+saturate(n.y)*.19+
         float3(1.17,.878,.36)*occ*translucency*(.74+.78*back);
    col+=(edge*.086+vein*.12)*float3(1.,.94,.39)*(.4+.6*occ);
  } else {
    // Meandering fissures between raised bark plates, with independent
    // smaller splits, lichen and a normal derived from the relief.
    float2 st=o.uv;
    float2 p=st*float2(24.,6.1);
    p.x+=(fbm(p*.84)-.5)*1.44+.17*noise(p*5.1);
    float cut=abs(noise(p*1.72)-.5);
    float split=abs(noise(p*float2(4.5,2.4))-.54);
    float coarse=fbm(p*2.7),grain=noise(st*275.);
    float relief=(.31+.52*smoothstep(.021,.196,cut)+.16*smoothstep(.03,.24,split))*
                 (.64+.84*coarse+.31*(grain-.5));
    float lichen=smoothstep(.59,.72,fbm(st*8.)+.22*(grain-.5));
    float moss=smoothstep(.49,.74,fbm(o.p.xz*1.6+o.p.y*.65)+.36*(coarse-.5));
    float3 dx=dfdx(o.p),dy=dfdy(o.p);
    float3 u=cross(dy,n),v=cross(n,dx);
    float det=dot(dx,u);
    float3 perturbed=normalize(n-.0056*sign(det)*(u*dfdx(relief)+v*dfdy(relief))/max(abs(det),.0000001));
    float near=1.-smoothstep(6.,25.,length(d));
    n=normalize(mix(n,perturbed,near*.84));
    float sky=saturate(dot(n,float3(.51,.81,-.29)));
    col=mix(col,float3(.315,.39,.117),.89*moss);
    col=mix(col,float3(.599,.641,.57),lichen*.76);
    col*=mix(.91,relief,near)*(float3(.37,.42,.49)+sky*.29+occ*float3(1.34,1.19,.70)*saturate(dot(n,sun)+.12));
  }
  return float4(haze(col,d),alpha);
}
struct Root { packed_float3 p; float h,c,s,dry,gain; };
Out plantAt(uint i,uint inst,device const V *v,constant C &c,device const Root *r,device const float2 *wind) {
  Root a=r[inst];
  float3 base=a.p;
  float2x2 rotate=float2x2(float2(a.c,a.s),float2(-a.s,a.c));
  float dist=length(base.xz-c.eye.xz);
  V b=v[i];
  float3 q=b.p,n=b.n,col=float3(b.col.rgb)/255.;
  float t=c.eye.w;
  float fade=1.-smoothstep(27.+a.gain*7.,46.,dist);
  if(b.m.x==25) {
    float k=float(b.m.w);
    float l=k>5.?1.-smoothstep(5.,9.,dist):k>1.?1.-smoothstep(14.,21.,dist):1.;
    q.y*=l;
    float expand=1.+smoothstep(5.,11.,dist)*.82+smoothstep(14.,24.,dist)*1.6;
    q.xz+=float2(-n.z,n.x)*(b.uv.x-.5)*.021*(expand-1.);
    float fan=a.s*.16+.17*sin(a.c*6.+a.s*9.+k);
    q.xz+=q.xz*fan*b.uv.y;
    q.y*=1.+.19*fan;
    col=mix(col,col*float3(1.49,1.07,1.31),a.dry*.78);
  }
  if(b.m.x==6) {
    // All vertices of a side shoot share the same root key.
    float include=smoothstep(.03,.16,a.s+.27)*(1.-smoothstep(.48,.72,a.s))*(1.-smoothstep(6.,9.,dist));
    q=mix(float3(.035,.31,.022),q,include);
  }
  if(b.m.x==7) col*=.83+.24*abs(n.y);
  if(b.m.x==3) {
    // Drop and deflect each panicle by a stable amount around the stalk tip.
    float variety=sin(a.s*21.+a.c*17.);
    float3 joint=float3(.107,.641,.021);
    float3 spray=q-joint;
    spray.y-=spray.x*(.47*a.s+.23*a.c+.34*variety);
    spray.z+=spray.x*a.s*.47;
    spray.xz*=float2(.775+.22*variety,.88-.27*variety);
    q=joint+spray*(.88+.12*a.c);
    col*=.89+.14*variety;
  }
  if(b.m.x==4 || b.m.x==5) {
    // All florets, stamens and petals pivot about the same stem joint.
    uint type=b.m.z;
    float3 joint=float3(.064,type==2?.61:type==3?.72:.68,.051);
    float open=sin(a.s*6.71+a.c*13.72);
    float angle=.24*sin(9.3*a.s-15.1*a.c);
    float2x2 tilt=float2x2(float2(cos(angle),sin(angle)),float2(-sin(angle),cos(angle)));
    float3 local=(q-joint)*(.94+.113*open);
    local.xy=tilt*local.xy;
    n.xy=tilt*n.xy;
    if(b.m.x==4) {
      local.y+=(type==3?.014:.006)*open*b.uv.y*b.uv.y;
      col*=float3(.965+.062*a.s,.986+.087*a.c,1.+.133*open);
    }
    q=joint+local;
  }
  q.xz=rotate*q.xz;
  n.xz=rotate*n.xz;
  // Preserve the rest pose at the path. Root coordinates, never the camera,
  // set the wave phase. Even when a tile changes detail it keeps its motion.
  float h=max(q.y,0.);
  float2 root=base.xz;
  float k=float(b.m.w);
  uint species=b.m.z;
  bool blade=species==0;
  float bend=.059+.067*sin(dot(root,float2(.77,.39))-4.075)+.029*sin(dot(root,float2(2.42,-.8))-7.75);
  if(blade) bend+=.029*sin(1.7*root.x+2.6*root.y-5.875)+.013*a.s;
  q.xz+=float2(bend,.031*cos(root.y-2.5))*h*h*1.7;
  q.y*=a.h*fade;

  // A broad front with small eddies and an inertial delay for heavy heads.
  // Species order: grass, oats, daisies, poppies, cornflowers.
  float lag=blade?.015:species==1?.075:species==3?.155:.108;
  float compliance=blade?1.54:species==1?.95:species==2?.27:species==3?.236:.34;
  float phase=dot(root,float2(2.13,-1.7))+a.c*1.6;
  float delay=dot(root-float2(1.5,-20.),float2(.163,.035))
              +.114*sin(dot(root,float2(.61,.96)))+.065*sin(phase)+lag;
  float2 pulse=windAt(wind,delay);
  float sway=sin(phase-1.62*t)+.47*sin(2.3*root.y+1.24*root.x-2.47*t);
  float flutter=sin(8.7*t+phase+(blade?.78*k:0.));
  float2 motion=pulse*(1.+.118*flutter+.056*sway)+float2(.026*sway,.018*cos(phase-t*1.74));
  float flex=compliance*clamp(a.h,.44,1.26)*(.92+.12*a.s+.06*a.c);

  // Bend stem in an arc; beyond the neck rotate the flower head as a unit.
  // The integrated tangent preserves length and leaves the root stationary.
  float neck=blade?.49:species==1?.641:species==2?.61:species==3?.72:.68;
  float u=min(h,neck);
  float2 angle=motion*(flex*u);
  float theta2=dot(angle,angle);
  float sinc=1.-theta2*(.16666667-theta2*.00833333);
  float cosc=.5-theta2*(.04166667-theta2*.00138889);
  float stem=u*a.h*fade;
  float extra=q.y-stem;
  float proj=dot(q.xz,angle);
  float2 shift=angle*(cosc*(stem-proj)+sinc*extra);
  q.y=max(q.y*.14,stem*sinc+(1.-theta2*cosc)*extra-proj*sinc);
  q.xz+=shift;
  float tilt=dot(n.xz,angle);
  n.xz+=angle*(sinc*n.y-cosc*tilt);
  n.y=n.y*(1.-theta2*cosc)-tilt*sinc;
  if(b.m.x==4) {
    float edge=b.uv.y*b.uv.y;
    float ripple=sin(21.*t+phase+4.*b.uv.x+dot(b.p.xz,float2(79.,-33.)));
    q+=n*(edge*ripple*(.00032+.0029*abs(pulse.x)));
  }
  float3 p=base+q;
  float back=pow(saturate(dot(normalize(p-c.eye.xyz),sun)),5.);
  float light=saturate(dot(n,sun)*.6+.54);
  float ao=.256+.744*smoothstep(.01,.406,h);
  float3 rim=float3(1.,.793,.386)*back;
  if(b.m.x==4) {
    col*=float3(1.13,1.,.97)*(.55+.61*light+.33*back);
    if(species==2) col*=.83;
    if(species==4) col*=float3(1.04,1.07,1.04);
  } else if(b.m.x!=5) {
    float bladeGlint=pow(saturate(1.-abs(dot(n,normalize(p-c.eye.xyz)))),5.);
    if(b.m.x==25) light=.39+.66*abs(dot(n,sun));
    float3 daylight=float3(.53,.641,.81)+float3(.64,.595,.356)*light;
    float3 gleam=(bladeGlint*.27+.053)*rim;
    col=(col*(daylight+rim*.58)+gleam)*ao;
    if(b.m.x==3) col=col*float3(.886,.88,.991)+float3(.273,.218,.173)*back;
  }
  col*=a.gain;
  if(b.m.x==4 && col.r>col.g*2.) {
    col*=.62+.31*light;
    col.g+=.128*back*b.uv.y;
    col.b+=.032*back;
  }
  return {project(p-c.eye.xyz,c),p,n,haze(col,p-c.eye.xyz),b.uv,float(b.m.x),h};
}
vertex Out grow(uint i [[vertex_id]],uint inst [[instance_id]],device const V *v [[buffer(0)]],
                constant C &c [[buffer(1)]],device const Root *r [[buffer(2)]],device const float2 *wind [[buffer(3)]]) {
  return plantAt(i,inst,v,c,r,wind);
}
vertex float4 grassLight(uint i [[vertex_id]],uint inst [[instance_id]],device const V *v [[buffer(0)]],
                constant C &c [[buffer(1)]],device const Root *r [[buffer(2)]],device const float2 *wind [[buffer(3)]]) {
  return float4(localLight(plantAt(i,inst,v,c,r,wind).p,c),1);
}
fragment float4 leafPS(Out o [[stage_in]],depth2d_array<float> actors [[texture(5)]],constant C &c [[buffer(1)]],depth2d<float> crowns [[texture(1)]],depth2d<float> blades [[texture(2)]],depth2d<float> moving [[texture(4)]]) {
  float3 col=o.col;
  if(o.mat>20.) {
    float rib=abs(o.uv.x-.5);
    float fibres=.5+.5*sin(o.uv.x*38.+o.uv.y*2.);
    col*=.92+.19*fibres;
    col*=.87+.13*(1.-smoothstep(.43,.51,o.uv.x))+.16*exp(-rib*33.);
    float edge=smoothstep(.32,.50,rib);
    float shimmer=pow(saturate(dot(normalize(o.p-c.eye.xyz),sun)),9.);
    float filaments=sin(183.*o.uv.y+sin(o.uv.x*21.)+o.p.x*91.);
    float glitter=pow(saturate(filaments),12.)*edge*edge;
    col+=float3(.34,.253,.139)*edge*shimmer*o.param;
    col+=float3(1.,.79,.44)*glitter*shimmer*smoothstep(.11,.42,o.param)*.47;
  } else if(o.mat>3.5 && o.mat<4.5) {
    float b=clamp(o.uv.x,-1.,1.),t=saturate(o.uv.y);
    float wrinkle=b*12.+.59*sin(t*8.+b*7.);
    float veins=.5+.5*sin(wrinkle*5.+sin(t*16.+wrinkle));
    float fold=sin(wrinkle)*.088+sin(2.4*wrinkle+.81*t)*.045;
    float thin=saturate(1.-length(o.p-c.eye.xyz)*.24);
    float tissue=noise(float2(b,t)*float2(81.,46.))-.5;
    col*=1.+thin*(.14*tissue+.061*sin(48.*b+7.*t+tissue));
    col*=1.+thin*(fold*1.01-.138*pow(veins,5.)+.18*pow(abs(b),8.));
    float channel=b+.062*sin(7.*b+5.*t)+.026*tissue+.032*sin(9.*t+11.*b);
    float ribs=pow(.5+.5*cos(channel*43.+1.9*sin(b*14.)),7.);
    float scarlet=smoothstep(.06,.32,col.r-col.g);
    float glow=pow(saturate(dot(normalize(o.p-c.eye.xyz),sun)),8.);
    float folds=sin(18.*channel+2.6*t+sin(7.*b))*.11+.16*tissue;
    col*=1.+thin*scarlet*(folds-.217*ribs);
    col+=float3(.31,.144,.042)*thin*scarlet*glow*t*(1.+folds*3.);
    col+=float3(.137,.079,.031)*smoothstep(.9,1.,t)*thin;
  } else if(abs(o.mat-6.)<.1 || abs(o.mat-2.)<.1) {
    float3 n=normalize(o.n);
    float rim=pow(saturate(1.-abs(dot(n,normalize(o.p-c.eye.xyz)))),2.5);
    float back=pow(saturate(dot(normalize(o.p-c.eye.xyz),sun)),6.);
    col*=.74+.28*abs(n.y)+.11*noise(o.uv*96.);
    col+=float3(.61,.43,.13)*rim*back;
    if(o.mat>5.5) col*=.86+.24*noise(o.p.xy*370.);
  } else if(o.mat>6.5) {
    col*=.75+.27*smoothstep(-.09,.07,o.uv.x)+.21*exp(-abs(o.uv.x)*36.);
  }
  float sh=shade(o.p,c,crowns,blades,moving)*plotLight(o.p,c,actors);
  float transmission=abs(o.mat-4.)<.1 ? .52 : .16;
  float back=pow(saturate(dot(normalize(o.p-c.eye.xyz),sun)),8.);
  float3 shadeTint=float3(.583,.661,.766);
  if(abs(o.mat-3.)<.1) shadeTint=float3(.811,.819,.896);
  col*=mix(shadeTint,float3(1.),mix(sh,1.,transmission*back));
  if(o.mat>20.) col+=float3(.042,.072,.054)*(1.-sh)*smoothstep(.1,.45,o.param);
  return float4(col,1);
}
// Depth from the resolved 4x MSAA pass, in reciprocal metres. A close
// focus when crouching keeps pollen and petals sharp against the far slope.
fragment float4 lensPS(Sky o [[stage_in]],constant float &height [[buffer(0)]],
    texture2d<float> image [[texture(0)]],depth2d<float> depth [[texture(1)]],
    constant C &c [[buffer(1)]],depth2d<float> crowns [[texture(2)]],depth2d<float> moving [[texture(4)]]) {
  constexpr sampler sm(coord::pixel,address::clamp_to_edge,filter::linear);
  float2 sz=float2(image.get_width(),image.get_height());
  float2 p=c.outputInfo.x>.5 ? o.pos.xy*sz/c.outputInfo.xy : o.pos.xy;
  float low=1.-smoothstep(.52,1.38,height);
  float focus=mix(.18,1.39,low);
  float inv=(1.-depth.read(uint2(p)))/c.outputInfo.z;
  float radius=min(18.,abs(inv-focus)*mix(1.14,6.91,low));
  float3 col=clamp(image.sample(sm,p).rgb,0.,2.8);
  if(radius>.44) {
    float3 sum=col;
    float weight=1.;
    float2 dir=float2(.89,.46);
    for(int i=0;i<36;i++) {
      dir=float2(-.73737*dir.x-.67549*dir.y,.67549*dir.x-.73737*dir.y);
      float2 q=p+dir*(radius*sqrt((i+.5)/36.));
      float3 tap=clamp(image.sample(sm,q).rgb,0.,2.8);
      float w=.9+dot(tap,tap)*.21;
      sum+=tap*w; weight+=w;
    }
    col=mix(col,sum/weight,smoothstep(.44,1.,radius));
  }
  // Integrate light through the same canopy that shades the meadow.
  // Stop at the visible surface. Stable interleaved noise spreads samples.
  float3 ray=normalize(o.ray);
  float cosTheta=saturate(dot(ray,sun));
  float forward=pow(cosTheta,12.);
  if(c.outputInfo.x>.5 && forward>.004) {
    // Opaque game objects are absent from the oak atlas. Check the same
    // resolved depth as the HUD camera before drawing the solar glint.
    float4 disc=c.vp*float4(sun,0.);
    float2 uv=disc.xy/max(.0001,disc.w)*.5+.5;
    if(all(uv>0.) && all(uv<1.)) {
      float z=depth.read(uint2(uv*sz));
      forward*=smoothstep(.998,.9997,z);
    }
  }
  if(forward>.004) {
    float reach=min(length(o.ray)/max(.001,inv),49.);
    float3 from=wide(c.eye.xyz);
    float3 step=(wide(c.eye.xyz+ray*reach)-from)/24.;
    float jitter=fract(52.982*fract(dot(p,float2(.06711056,.00583715))));
    float3 q=from+step*jitter;
    float lit=0.;
    for(int j=0;j<24;j++,q+=step) {
      float light=canopy(crowns,moving,q.xy*float2(.5,-.5)+.5,q.z-.0004);
      lit+=mix(light,1.,smoothstep(.9,1.,max(abs(q.x),abs(q.y))));
    }
    float amount=lit*(reach/(49.*24.));
    float cone=pow(cosTheta,48.);
    // The light shafts are strongest where sun and shade alternate in
    // nearby air. Keep a clear view of the more distant field boundaries.
    float fringe=amount*(1.-amount);
    col+=float3(.43,.285,.119)*fringe*cone;
    float dust=amount*cone*(1.-smoothstep(.01,.17,ray.y));
    col+=float3(.31,.207,.108)*dust;
    float glow=pow(cosTheta,145.);
    // The solar disc can be hidden even though neighbouring gaps are bright.
    // Test the canopy at the eye, and fade glints behind close blooms.
    float2 v=lightSpace(ray).xy;
    float r=length(v);
    if(r<.12) {
      float front=canopy(crowns,moving,from.xy*float2(.5,-.5)+.5,from.z-.00018);
      float a=atan2(v.y,v.x);
      float streak=pow(abs(cos(a*5.+.46)),17.);
      float spark=exp(-r*39.)*(.44+streak*.67)*(1.-smoothstep(.075,.12,r));
      col+=float3(1.,.61,.265)*spark*front*smoothstep(.04,1.,reach);
    }
    col+=float3(1.,.605,.24)*amount*(.127*forward+.42*glow);
    // Warm diffusion around bright gaps between leaves and seed heads.
    float2 dir=float2(.89,.46);
    float3 bloom=0.;
    for(int i=0;i<16;i++) {
      dir=float2(-.73737*dir.x-.67549*dir.y,.67549*dir.x-.73737*dir.y);
      float3 hot=image.sample(sm,p+dir*(2.+float(i)*1.61)).rgb;
      bloom+=clamp(hot-.84,0.,1.4);
    }
    col+=bloom*(.009*forward+.015*glow);
  }
  float2 uv=p/sz*2.-1.;
  float y=saturate(dot(col,float3(.26,.65,.09)));
  col=mix(float3(y),col,.925);
  col=col*(1.07-.084*dot(uv,uv))+float3(.006,.009,.018)*(1.-y);
  col+=float3(.032,.009,-.014)*y*(1.-y)*3.;
  float3 hot=max(col-.746,0.);
  col=min(col,.746)+.277*(1.-exp(-hot*3.86));
  return float4(col*c.outputInfo.w,1);
}
)MSL"
