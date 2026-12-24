// Night Owl. Metres, +Y up, +Z towards street. One instance record per primitive.
#include <simd/simd.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <random>
#include <vector>
namespace OwlModel {
struct Builder {
using V=simd_float3;
using Q=simd_float4;
V X{1,0,0},Y{0,1,0},Z{0,0,1};
Q q4(V a,float b){return {a.x,a.y,a.z,b};}
struct Prim { Q o,x,y,z,b,c; };
std::vector<Prim> objects;
enum {PLAIN, WALL, CEMENT, STEEL, GLASS, EMIT, SHUTTER, PRINT, TILE, WOOD, LEAF, VINYL, BRICK, RUBBER, BRASS};
V ink{.018,.016,.018},steel{.45,.42,.39},bone{.73,.65,.53},red{.38,.014,.012},teal{.006,.100,.106},rust{.18,.042,.016},gold{.83,.5,.18};
V neon{24,1.08,.56},warm{16,12,8},ice{.48,7,10},pink{11,.55,6};
std::mt19937 rng{3921};
float rand1(){return (rng()>>8)/16777216.f;}
float rr(float a,float b){return a+(b-a)*rand1();}
void shape(V o,V x,V y,V z,V b,V color,int mat,int type,float aux=0){
  objects.push_back({q4(o,type),q4(x,mat),q4(y,aux),q4(z,0),q4(b,0),q4(color,0)});
}
void box(V o,V size,V color,int mat=PLAIN,float yaw=0,float tilt=0,float aux=0){
 V x=X*cosf(yaw)+Z*sinf(yaw),z=Z*cosf(yaw)-X*sinf(yaw);
 shape(o,x,Y*cosf(tilt)+z*sinf(tilt),z*cosf(tilt)-Y*sinf(tilt),size*.5f,color,mat,0,aux);
}
void rod(V a,V b,float r,V color,int mat=PLAIN,bool cap=true){
 V y=simd_normalize(b-a),x=simd_normalize(simd_cross(y,fabsf(y.z)<.92f?Z:X));
 shape((a+b)*.5f,x,y,simd_cross(x,y),V{r,simd_length(b-a)*.5f+(cap?r:0),r},color,mat,cap?1:2);
}
void disc(V a,V b,float r,V c,int m=PLAIN){rod(a,b,r,c,m,false);}
struct Pen {
 Builder *builder;
 V o,u,v; float rad; V c; int m=EMIT;
 V pt(float a,float b){return o+u*a+v*b;}
 void line(float a,float b,float x,float y){if(fabsf(x-a)+fabsf(y-b)>1e-5f)builder->rod(pt(a,b),pt(x,y),rad,c,m);}
 void path(std::initializer_list<float> coords){
 auto p=coords.begin();float a=*p++,b=*p++;while(p!=coords.end()){float x=*p++,y=*p++;line(a,b,x,y);a=x;b=y;}}
 void arc(float x,float y,float r,float a=0,float b=360,int n=64){
 float t=a*.017453293f; for(int i=1;i<=n;i++){float k=(a+(b-a)*i/n)*.017453293f;
 line(x+r*cosf(t),y+r*sinf(t),x+r*cosf(k),y+r*sinf(k));t=k;}}
 void star(float x,float y,float s){
 path({x,y+s,x+s*.2f,y+s*.2f,x+s*.74f,y,x+s*.2f,y-s*.2f,x,y-s,x-s*.2f,y-s*.2f,x-s*.74f,y,x-s*.2f,y+s*.2f,x,y+s});}
 void label(std::string text,float height,float pitch){
 V mid=o; float pos=-(float(text.size())-1)*.5f*pitch;
 V U=u,W=v;u*=height*.58f;v*=height;
 for(char ch:text){
 o=mid+pos*U-.29f*height*U-height*.5f*W;
 switch(ch){
 case 'N':path({0,0,0,1,1,0,1,1});break;
 case 'I':line(.5,0,.5,1);break;
 case 'G':path({1,.80,.85,1,.2,1,0,.85,0,.14,.18,0,.8,0,1,.15,1,.46,.54,.46});break;
 case 'H':line(0,0,0,1);line(1,0,1,1);line(0,.5,1,.5);break;
 case 'T':line(0,1,1,1);line(.5,.94,.5,0);break;
 case 'O':path({0,.30,0,.70,.07,.87,.24,.97,.50,1,.76,.97,.93,.87,1,.70,1,.30,.93,.13,.76,.03,.5,0,.24,.03,.07,.13,0,.30});break;
 case 'W':path({0,1,.16,0,.5,.52,.84,0,1,1});break;
 case 'L':path({0,1,0,0,1,0});break;
 case 'A':path({0,0,.45,1,.55,1,1,0});line(.22,.37,.78,.37);break;
 case 'P':path({0,0,0,1,.7,1,1,.89,1,.61,.8,.50,.1,.50});break;
 case 'E':path({1,1,0,1,0,0,1,0});line(.05,.5,.78,.5);break;
 case 'K':line(0,0,0,1);path({1,1,0,.45,1,0});break;
 }
 pos+=pitch;
 }o=mid;u=U;v=W;
 }
};
void owl(V center,V right,V outward) {
 disc(center-.14f*outward,center,.995,V{.055,.019,.016},STEEL);
 disc(center,center+.021f*outward,.969,V{.024,.016,.018},VINYL);
 auto draw=[&](float r,V c,float z){return Pen{this,center+z*outward,right,Y,r,c};};
 Pen rim=draw(.018,steel,.025);rim.m=STEEL;rim.arc(0,0,.979,0,360,122);
 Pen a=draw(.009,neon,.060);a.arc(0,0,.916,0,360,124);
 Pen b=draw(.008,warm,.058); b.arc(0,0,.854,51,129,39);b.arc(0,0,.854,150,210,29);b.arc(0,0,.854,-30,30,29);
 b.star(0,.707,.084);

 for(float s:{-1.f,1.f}){
 a=draw(.013,neon,.078); a.u*=s;
 b=draw(.010,warm,.089);b.u*=s;
 a.path({.025,.245,.173,.398,.40,.48,.693,.639,.592,.32,.66,.16,.598,.17,.703,-.064,.557,-.012,.629,-.23,.470,-.168,.462,-.311,.31,-.39,.10,-.228});
 a.path({.026,.156,.155,.265,.42,.328,.557,.438,.48,.197,.366,.25,.224,.21,.115,.10});
 a.path({.057,-.053,.14,-.143,.338,-.256,.43,-.116,.529,-.075});
 b.arc(.295,.071,.162,167,381,26);b.arc(.295,.071,.089,150,390,21);
 b.line(.304,.07,.306,.045);
 a.path({.13,.442,.29,.563,.44,.556});a.line(.027,.375,.104,.513);
 a.path({.036,-.338,.18,-.484,.284,-.418});
 b.rad=.006;b.star(.747,.047,.067);
 a.rad=.006;a.path({.315,-.50,.431,-.413,.51,-.381});
 }
 Pen nose=draw(.011,warm,.091); nose.path({0,-.214,-.089,.005,0,.075,.089,.005,0,-.214});
 Pen tag=draw(.0075,warm,.07);tag.o-=.643f*Y;tag.label("INK",.152,.177);
 for(float s:{-1.f,1.f}){tag.line(.305*s,0,.484*s,0);tag.line(.316*s,-.035,.428*s,-.035);}
 for(int i=0;i<24;i++){float t=i*.261799f;V p=center+.94f*(right*cosf(t)+Y*sinf(t));rod(p,p+.035f*outward,.009,steel,STEEL);}
}
void plant(V p,float size){
 auto P=[&](V a){return p+size*a;};
 disc(P(V{0,0,0}),P(V{0,.42,0}),.235*size,ink,WALL);
 disc(P(V{0,.38,0}),P(V{0,.435,0}),.248*size,ink,STEEL);
 for(int j=0;j<7;j++){
 float t=j*2.4f, h=rr(.81,1.92);
 V a={.15f*cosf(t),h*1.14f,.12f*sinf(t)};
 rod(P(V{0,.3,0}),P(a),.018*size,V{.096,.055,.022},WOOD);
 for(int l=0;l<7;l++){
 float angle=rr(0,6.28),lgt=rr(.25,.51);
 V dir={cosf(angle),0,sinf(angle)},side=simd_cross(Y,dir),last=a;
 for(int k=1;k<=8;k++){
 float f=k/8.f;
 V pt=a+lgt*(f*dir+Y*(1.78f*f-1.92f*f*f));
 rod(P(last),P(pt),size*.003,V{.083,.095,.023},LEAF);last=pt;
 for(float s:{-1.f,1.f}){
 V out=simd_normalize(dir*.54f+s*side*.62f-Y*rr(.12f,.72f));
 float len=lgt*(.14+.41*sinf(f*3.1f));
 V n=simd_normalize(simd_cross(out,dir+Y*.46f));
 shape(P(pt+out*len*.5f),out,n,simd_cross(out,n),V{len*.51f,.0015f,.0095f}*size,V{.065,.16,.036}*rr(.4,1.5),LEAF,0);
 }}}
 }}
void fitout(){
 box(V{1.8,.028,-2.61},V{4.25,.056,5.55},bone,TILE);
 box(V{1.8,1.68,-4.65},V{4.2,3.4,.15},bone,WALL);
 box(V{1.8,3.24,-2.4},V{4.2,.12,4.8},bone,WALL);
 for(float x:{-.22f,3.71f}){
  box(V{x,1.61,-2.4},V{.1,3.22,4.8},bone,WALL);
  rod(V{x,3.05,-4.3},V{x,3.05,-.2},.025,pink,EMIT);
 }
 for(int j=0;j<3;j++)for(int i=0;i<6;i++){
  V p={.23f+i*.617f,1.12f+j*.745f,-4.53f};
  box(p,V{.596,.727,.06},ink);box(p+Z*.032f,V{.553,.687,.005},bone,PRINT,0,0,1+i+j*5);
 }
 for(float x:{.41f,3.02f}){
  rod(V{x,2.9,-4.2},V{x,2.9,0},.016,ink);
  for(int i=0;i<5;i++){
   V p={x,2.90f,-.58f-i*.835f};
   disc(p,p-Y*.14f,.065,ink,STEEL);disc(p-Y*.14f,p-Y*.15f,.058,warm,EMIT);
  }
 }
 for(float z:{-3.82f,-2.46f,-1.15f}){
  box(V{1.62,3.17,z},V{1.31,.04,.16},warm,EMIT);
  box(V{1.62,3.197,z},V{1.36,.06,.20},steel,STEEL);
 }
 for(int i=0;i<3;i++){
  float y=1.14f+i*.40f;
  box(V{.50f,y,-2.9f},V{1.29,.047,.245},ink,WOOD);
  for(int j=0;j<14;j++){V p={-.08f+j*.087f,y+.0235f,-2.84f};float h=rr(.09,.202);
   disc(p,p+Y*h,.032,j%3?teal:rust,VINYL);disc(p+Y*h,p+Y*(h+.052f),.017,ink);
   disc(p+Y*.038f,p+Y*(h-.022f),.033,j%2?bone:red,PLAIN);}
 }
 box(V{.63,.536,-.915},V{1.42,.97,.56},teal,WOOD);
 box(V{.63,.994,-.915},V{1.51,.075,.62},ink,VINYL);
 for(int i=0;i<27;i++)box(V{.002f+i*.049f,.524f,-.62f},V{.021,.84,.025},ink,WOOD);
 for(int j=0;j<6;j++){V p={.27f+j*.1f,1.028f,-.76f};
 disc(p,p+.135f*Y,.034,j%2?ink:rust,VINYL);disc(p+.135f*Y,p+.20f*Y,.012,ink);}
 box(V{.912,1.18,-.9},V{.414,.27,.036},ink,PLAIN,0,.19);
 box(V{.912,1.10,-.91},V{.063,.17,.1},steel,STEEL);
 // Reclining guest chair with stitched upholstery
 V p={2.14,.055,-2.41};
 disc(p,p+.065f*Y,.361,ink,STEEL);disc(p+.06f*Y,p+.51f*Y,.096,steel,STEEL);
 box(p+.55f*Y,V{.68,.125,.64},ink,VINYL);
 for(int j=0;j<10;j++)rod(p+V{-.29f,.636f,.25f-.056f*j},p+V{.29f,.636f,.25f-.056f*j},.048,red*.92f,VINYL);
 for(int j=0;j<9;j++){V a=p+Y*(.705f+.067f*j)-Z*(.25f+.024f*j);
 rod(a-X*.27f,a+X*.27f,.052,red*.92f,VINYL);}
 for(float s:{-.37f,.37f}){V a=p+X*s+.49f*Y;rod(a,a+.30f*Y,.025,steel,STEEL);rod(a+.32f*Y-.19f*Z,a+.32f*Y+.22f*Z,.054,ink,VINYL);}
 box(p+Y*1.395f-Z*.497f,V{.4,.21,.138},ink,VINYL,0,-.27);
 for(int j=0;j<8;j++){
 V a=p+Y*(.594f-.048f*j)+Z*(.32f+.043f*j);rod(a-X*.24f,a+X*.24f,.045,ink,VINYL);}
 V l={2.83,.1,-2.28};
 rod(l,l+Y*1.35f,.024,steel,STEEL);rod(l+Y*1.35f,l+V{.16,1.94,0},.022,ink);rod(l+V{.16,1.94,0},l+V{-.52,1.69,0},.022,ink);
 Pen lamp{this,l+V{-.52,1.63,0},X,simd_normalize(Z+.45f*Y),.015,warm};lamp.arc(0,0,.144);
}
void scene(){

 box(V{-2.99,2.15,1.40},V{.22,4.3,3.10},ink,WALL);
 box(V{-1.56,2.15,0},V{2.80,4.30,.32},ink,BRICK);
 box(V{3.625,2.15,0},V{.53,4.30,.32},ink,BRICK);
 box(V{1.61,3.43,0},V{3.84,1.74,.36},ink,WALL);
 box(V{.39,3.88,1.18},V{6.98,.18,2.4},ink,WALL);
 box(V{-1.62,1.34,.173},V{2.02,2.66,.08},ink,SHUTTER);
 for(float x:{-2.67f,-.566f})box(V{x,1.352,.24},V{.072,2.706,.104},ink,STEEL);
 box(V{-1.61,2.68,.247},V{2.23,.23,.245},ink,STEEL);
 for(int i=0;i<3;i++)for(int j=0;j<2;j++){
 V a={-2.22f+.586f*i,.71f+j*.812f+rr(-.06,.06),.218f+.003f*i+.001f*j};
 float t=rr(-.117,.117);
 shape(a,X*cosf(t)+Y*sinf(t),Y*cosf(t)-X*sinf(t),Z,V{.31,.413,.001},bone,PRINT,0,i+j*3);
 }
 // Round sign mounted on the return wall
 owl(V{-2.698f,1.63f,1.71f},-Z,X);
 for(float y:{.43f,2.84f,3.15f})rod(V{-2.845f,y,0},V{-2.845f,y,2.89f},.018,steel,STEEL);
 for(float x:{-.407f,3.66f}){
 rod(V{x,0,.258},V{x,3.83,.258},.039,ink,STEEL);
 for(int i=0;i<6;i++)disc(V{x,.13f+.68f*i,.258f},V{x,.164f+.68f*i,.258f},.051,steel,STEEL);}
 for(int i=0;i<27;i++){float x=-2.64+.239*i;
 rod(V{x,3.38f+.10f*cosf(.2f*i),.241f},V{x+.239f,3.38f+.10f*cosf(.2f*(i+1)),.241f},.013,ink);}
 for(float x:{-.26f,2.965f})box(V{x,3.48,.233},V{.278,.14,.12},ink,STEEL);
 box(V{1.61,2.98,.245},V{3.45,.64,.121},V{.014,.011,.014},STEEL);
 Pen title{this,{1.61,2.988,.405},X,Y,.012,neon};
 title.label("NIGHT OWL",.299,.333);
 for(float s:{1.f,-1.f}){
 title.rad=.007;title.line(-1.61,s*.243,1.61,s*.243);
 title.star(s*1.55,0,.071);}
 // Window and entry
 for(float x:{-.081f,1.39f,2.51f,3.34f})box(V{x,1.326,.115},V{.066,2.55,.105},ink,STEEL);
 for(float y:{.086f,2.52f})box(V{1.638,y,.119},V{3.49,.056,.136},steel,STEEL);
 box(V{.65,1.315,.112},V{1.43,2.39,.012},bone,GLASS);
 box(V{2.925,1.315,.112},V{.785,2.39,.012},bone,GLASS);
 float t=-1.49f;V d=V{cosf(t),0,sinf(t)},f=V{-sinf(t),0,cosf(t)},h={2.51,.082,.14};
 for(float x:{.02f,1.029f})box(h-x*d+1.19f*Y,V{.045,2.38,.064},steel,STEEL,t);
 for(float y:{.07f,2.34f})box(h-.526f*d+y*Y,V{1.05,.105,.06},steel,STEEL,t);
 box(h-.52f*d+1.18f*Y,V{.974,2.213,.009},bone,GLASS,t);
 V pull=h-.948f*d+.85f*Y+.09f*f;rod(pull,pull+.37f*Y,.018,steel,STEEL);
 for(float y:{0.f,.37f})rod(pull+y*Y,pull+y*Y-.09f*f,.015,steel,STEEL);
 Pen open{this,{.706f,1.69f,.026},X,Y,.0075,neon};open.label("OPEN",.171,.173);
 open.c=ice;open.rad=.005;open.line(-.314,.156,.314,.156);open.line(-.314,-.156,.314,-.156);
 open.arc(.314,0,.156,-90,90,25);open.arc(-.314,0,.156,90,270,25);
 box(V{.706,1.69,-.011},V{1.009,.357,.034},ink,STEEL);
 for(float x:{.389f,1.021f})rod(V{x,1.84,0},V{x,2.55,0},.003,ink);
 box(V{1.615,.025,.32},V{3.53,.05,.38},bone,WALL);
 box(V{1.89,.004,.817},V{1.19,.008,.612},ink,RUBBER);
 for(int i=0;i<18;i++)box(V{1.89f,.011f,.55f+i*.031f},V{1.139,.008,.009},ink*1.6f,RUBBER);
 plant(V{-.224,0,.612},1.13);
 for(int i=0;i<145;i++){
 float x=rr(-2.87,3.66),z=rr(.27,3.9);
 if(z>1.17&&i>38)continue;
 box(V{x,.002f,z},V{rr(.008,.066),.004f,rr(.008,.034)},(i%4?V{.27,.113,.021}:bone)*rr(.24,1.1),PLAIN,rr(0,6.2));
 }
 fitout();
 // Replaceable vent and drain, fixed to pavement joints
 box(V{-1.58,.001,1.22},V{.643,.004,.35},ink,RUBBER);
 for(int i=0;i<20;i++)box(V{-1.88f+i*.0314f,.004f,1.22f},V{.014,.007,.337},steel*.28f,STEEL);
 for(float s:{-1.f,1.f})box(V{-1.58f,.004f,1.22f+s*.165f},V{.65,.007,.016},steel*.23f,STEEL);
 for(int i=0;i<12;i++){
 V p={rr(-2.51,-.47),.006f,rr(.32,1.575)};float a=rr(0,6.28);V u=X*cosf(a)+Z*sinf(a);
 disc(p,p+u*.026f,.005,bone);disc(p+u*.026f,p+u*.039f,.005,rust);
 }
 for(int j=0;j<4;j++)for(float x:{1.38f,2.52f}){
 V p={x,.26f+.623f*j,.186f};
 disc(p,p+Z*.009f,.009,steel,STEEL);}
 for(int j=0;j<3;j++){
 box(V{1.181f,.98f-.153f*j,.121f},V{.149,.122,.003},bone,PRINT,0,0,5+j);
 }
 // Skirting strips and seams around the door
 for(float x:{-.087f,1.38f,2.51f,3.34f})
 box(V{x+.025f,1.314f,.17f},V{.007,2.411,.012},steel,STEEL);
 box(V{1.623,.061,.435},V{3.525,.015,.029},steel,STEEL);
 for(int j=0;j<4;j++)box(V{1.263f+.388f*j,.064f,.338f},V{.011,.016,.143},ink,STEEL);

 // Retrofitted brass face sign and painted frame
 Pen sign{this,V{.635,.58,-.589},X,Y,.009,gold,BRASS};
 sign.label("TATTOO",.171,.168);
 for(float s:{-1.f,1.f}){
 sign.rad=.004;sign.line(-.51,s*.148,.51,s*.148);
 sign.star(s*.56,0,.047);}
 // Stylist station on the side wall
 for(int j=0;j<3;j++){
 float z=-1.02f-j*1.26f;
 box(V{3.594,1.68f,z},V{.076,1.57,.984},ink,STEEL);
 box(V{3.545,1.68f,z},V{.031,1.48,.899},steel,STEEL);
 box(V{3.539,.82f,z},V{.374,.086,1.08},ink,WOOD);
 for(float s:{-.41f,.41f})rod(V{3.51,1.07f,z+s},V{3.51,2.29f,z+s},.014,warm*.28f,EMIT);
 for(int i=0;i<5;i++){
 V p={3.428f,.868f,z+.115f*i-.295f};disc(p,p+Y*.154f,.038,i%2?rust:teal,VINYL);
 disc(p+Y*.154f,p+Y*.181f,.022,ink);disc(p+Y*.035f,p+Y*.097f,.039,bone);}
 }
 for(int j=0;j<4;j++){
 V p={-2.85f,.045f+j*.094f,1.012f};rod(p,p+.48f*Z,.014,ink,STEEL);
 }
 for(int i=0;i<3;i++){float x=-1.61f+.58f*i;box(V{x,2.625f,.381f},V{.231,.04,.05},ink,STEEL);}
 // ventilation louvres and fuse box
 box(V{-1.58,3.126,.21},V{1.96,.415,.08},ink,STEEL);
 for(int i=0;i<8;i++)box(V{-1.58f,2.98f+i*.042f,.262f},V{1.891,.022,.052},steel*.28f,STEEL,0,.28);
 box(V{3.595,1.17,.251},V{.442,.61,.163},steel*.51f,STEEL);
 for(int i=0;i<4;i++)box(V{3.608f,1.305f+.025f*i,.339f},V{.20,.008,.01},ink);
 for(float x:{3.53f,3.67f})rod(V{x,.91,.26},V{x,0,.26},.019,steel,STEEL);
 // service light
 rod(V{-.613,2.89,.209},V{-.613,2.89,.592},.016,ink,STEEL);
 disc(V{-.613,2.86,.572},V{-.613,2.70,.572},.074,ink,STEEL);
 disc(V{-.613,2.699,.572},V{-.613,2.68,.572},.07,warm,EMIT);

}
};
}
