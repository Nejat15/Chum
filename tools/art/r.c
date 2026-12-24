// SDF sculptor + mezzotint scratch pass.  usage: r scene out.ppm size [key=val ...]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <omp.h>
typedef struct{float x,y,z;}v3;
static inline v3 V(float a,float b,float c){v3 r={a,b,c};return r;}
static inline v3 add(v3 a,v3 b){return V(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline v3 sub(v3 a,v3 b){return V(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline v3 mul(v3 a,float s){return V(a.x*s,a.y*s,a.z*s);}
static inline float dot(v3 a,v3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline float len(v3 a){return sqrtf(dot(a,a));}
static inline v3 norm(v3 a){return mul(a,1/(len(a)+1e-9f));}
static inline v3 cross(v3 a,v3 b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline float cl(float x,float a,float b){return x<a?a:x>b?b:x;}
static inline float ss(float a,float b,float x){x=cl((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static inline float mix(float a,float b,float t){return a+(b-a)*t;}
static inline float smin(float a,float b,float k){float h=fmaxf(k-fabsf(a-b),0)/k;return fminf(a,b)-h*h*k*.25f;}
static inline float smax(float a,float b,float k){return -smin(-a,-b,k);}
static inline float gs(float x,float w){x/=w;return expf(-x*x);}
static inline float hs(int x,int y,int z){unsigned n=x*374761393u+y*668265263u+z*2147483647u*3u+z*1274126177u;n=(n^(n>>13))*1274126177u;n^=n>>16;return (n&0xffffff)/16777215.f;}
static float ns(v3 p){int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);float a=p.x-x,b=p.y-y,c=p.z-z;a=a*a*(3-2*a);b=b*b*(3-2*b);c=c*c*(3-2*c);
 #define H(i,j,k) hs(x+i,y+j,z+k)
 return mix(mix(mix(H(0,0,0),H(1,0,0),a),mix(H(0,1,0),H(1,1,0),a),b),mix(mix(H(0,0,1),H(1,0,1),a),mix(H(0,1,1),H(1,1,1),a),b),c)*2-1;}
static float fbm(v3 p,int o){float s=0,a=.5f;while(o--){s+=a*ns(p);p=mul(p,2.03f);p.x+=7.1f;a*=.5f;}return s;}
static float sph(v3 p,v3 c,float r){return len(sub(p,c))-r;}
static float ell(v3 p,v3 c,v3 r){p=sub(p,c);v3 q=V(p.x/r.x,p.y/r.y,p.z/r.z);float k0=len(q),k1=len(V(q.x/r.x,q.y/r.y,q.z/r.z));return k0<1e-4f?-fminf(r.x,fminf(r.y,r.z)):k0*(k0-1)/k1;}
static float cap(v3 p,v3 a,v3 b,float ra,float rb){v3 pa=sub(p,a),ba=sub(b,a);float h=cl(dot(pa,ba)/dot(ba,ba),0,1);return len(sub(pa,mul(ba,h)))-mix(ra,rb,h);}
static float box(v3 p,v3 c,v3 b,float r){p=sub(p,c);v3 q=V(fabsf(p.x)-b.x+r,fabsf(p.y)-b.y+r,fabsf(p.z)-b.z+r);v3 m=V(fmaxf(q.x,0),fmaxf(q.y,0),fmaxf(q.z,0));return len(m)+fminf(fmaxf(q.x,fmaxf(q.y,q.z)),0)-r;}
static v3 rx(v3 p,float a){float c=cosf(a),s=sinf(a);return V(p.x,c*p.y-s*p.z,s*p.y+c*p.z);}
static v3 ry(v3 p,float a){float c=cosf(a),s=sinf(a);return V(c*p.x+s*p.z,p.y,-s*p.x+c*p.z);}
static v3 rz(v3 p,float a){float c=cosf(a),s=sinf(a);return V(c*p.x-s*p.y,s*p.x+c*p.y,p.z);}

enum{PORC=50,TAPE,PLATEM,PAPER,LAMP,PLANK,FLOORB,GRILLE,FACEW};
enum{MASH=40,ZEST,HERB,ROE,SAUCE};
enum{NONE,SKIN,EYE,CLOTH,HAIR,METAL,WOOD,MEAT,BONE,ROBE,GOLD,MASK,SHELL,SCALE,CHINA,TILE,IRON,ICE,VEG,GLASS,DARK,RIND,INKY};
/* ---- parameters ---- */
#define PR(X) X(w,0) X(gaunt,.4) X(age,.3) X(sp,.3) X(open,.045) X(iris,.062) X(slitp,0) X(mw,.27) X(mc,0) X(mo,.012) X(teeth,0) X(nose,1) X(jaw,1) X(brow,1) X(gill,0) X(hair,0) X(hat,0) X(beard,0) X(must,0) X(glass,0) X(pearl,0) X(bow,0) X(arm,0) X(band,0) X(tat,0) X(yaw,0) X(pitch,0) X(roll,0) X(crowd,0) X(seed,1) X(asym,1) X(cloth,.5) X(lx,-.55) X(ly,.75) X(lz,.55) X(hw,1.9) X(cx,0) X(cy,-.35) X(look,0) X(lookx,0) X(item,0) X(mut,0) X(right,0) X(night,1) X(scar,0) X(watch,0) X(close,0) X(expo,1) X(sag,0) X(kind,0) X(lids,0) X(stripe,0) X(apron,0) X(cut,0) X(noext,0) X(clean,0) X(st,0) X(noring,0) X(shut,0) X(noknife,0) X(mask,0) X(blank,0) X(hollow,0) X(frost,0) X(figs,0) X(only,0)
#define D(n,v) static float n##_=v;
PR(D)
enum{S_HEAD,S_ITEM,S_HANDL,S_HANDR,S_PIECES,S_PAN,S_PLATE,S_NINE,S_GALLEY,S_CLOCHE,S_BOAT,S_TITLE,S_HANDS,S_GARN,S_BURN,S_DISH,S_BOARD,S_CORR,S_DECK,S_WALL,S_RADIO,S_POOL,S_BALL,S_TABLE};
static int scene;
#define NEAR(d) ((d)<.12f)

/* ---- head: x right, y up, z to viewer ---- */
static v3 headp(v3 p){p=sub(p,V(0,-.5f,-.2f));p=ry(p,-yaw_);p=rx(p,pitch_);p=rz(p,roll_);p=add(p,V(0,-.5f,-.2f));
 float a=asym_;p.x+=a*(.03f*sinf(p.y*2.3f+seed_)+.03f*p.y);p.y+=a*.055f*p.x*sinf(seed_*1.7f);return p;}
static float mouthY(float x){return -.60f+mc_*(x*x)/(mw_*mw_+.02f)*.12f-.02f*asym_*x;}
static float faceBase(v3 p){
 float ax=fabsf(p.x),g=gaunt_;v3 q=V(ax,p.y,p.z);
 float d=ell(p,V(0,.42f,-.18f),V(.74f,.82f,.92f));
 d=smin(d,ell(p,V(0,-.32f,.1f),V(.56f*jaw_,.78f,.66f)),.3f);
 d=smin(d,sph(q,V(.13f*jaw_,-1.0f-.04f*jaw_,.42f),.15f),.28f);
 d=smin(d,cap(q,V(.56f*jaw_,-.5f,-.08f),V(.16f,-1.0f,.36f),.12f,.1f),.2f);           // jaw line
 d=smin(d,sph(q,V(.47f,-.1f,.44f),.17f),.2f);                                          // cheekbone
 d=smin(d,cap(q,V(.08f,.25f,.72f),V(.44f,.27f,.52f),.1f*brow_,.08f),.14f);              // brow
 d=smax(d,-ell(q,V(.62f,-.42f,.52f),V(.2f,.26f,.22f)),.01f+.36f*g);                     // hollow cheek
 d=smax(d,-sph(q,V(.70f,.32f,.42f),.12f),.2f);                                          // temple
 d=smax(d,-ell(q,V(sp_,.05f,.90f),V(.2f,.14f,(.26f+.05f*g)*(blank_>.5f?.62f:1))),blank_>.5f?.30f:.13f);                       // socket
 float n=nose_;
 if(blank_>.5f){d=smin(d,cap(p,V(0,.12f,.68f),V(0,-.18f,.76f),.05f,.08f),.22f);d=smin(d,ell(p,V(0,-.6f,.60f),V(.26f,.20f,.15f)),.2f);}else{
 d=smin(d,cap(p,V(0,.16f,.72f),V(.012f,-.19f*n,.93f+.05f*n),.055f,.085f),.1f);
 d=smin(d,sph(p,V(.012f,-.22f*n,.96f+.05f*n),.095f),.06f);
 d=smin(d,sph(q,V(.105f,-.245f*n,.88f),.068f),.05f);
 d=smax(d,-ell(q,V(.055f,-.315f*n,.95f),V(.034f,.045f,.07f)),.03f);}
 d=smin(d,ell(p,V(0,-.6f,.62f),V(.26f,.17f,.17f)),.16f);                                // muzzle
 // ears
 v3 e=ry(sub(q,V(.76f,-.02f,-.1f)),-.5f);
 float ear=ell(e,V(0,0,0),V(.06f,.24f,.15f));ear=smax(ear,-ell(e,V(.06f,.02f,.02f),V(.05f,.16f,.09f)),.05f);
 d=smin(d,ear,.05f);
 // neck
 d=smin(d,cap(p,V(0,-.75f,-.25f),V(0,-2.1f,-.42f),.36f-.05f*g,.46f),.16f);
 d=smin(d,cap(q,V(.46f,-.62f,-.12f),V(.1f,-1.85f,.08f),.07f,.06f),.1f);
 d=smin(d,ell(p,V(0,-1.36f,.06f),V(.1f,.13f,.1f)),.1f);
 d=smin(d,cap(q,V(.1f,-1.90f,.06f),V(.52f,-2.00f,-.26f),.055f,.04f),.2f);
 return d;}
static float eyeOpenD(v3 p,float s){float u=(p.x*s-sp_)/.165f;float yc=.055f+.018f*u+(s>0?.012f*asym_:-.01f*asym_)-sag_*.05f*u;
 float o=open_*(s>0?1:1-.18f*asym_);float h=o*(1-u*u);return fmaxf(fabsf(p.y-yc)-fmaxf(h,.004f),(fabsf(u)-1)*.165f);}
static float eyelidY(v3 p,float s){float u=(p.x*s-sp_)/.165f;return .055f+.018f*u;}
static float headSkin(v3 p,float*fb){
 float b=faceBase(p);*fb=b;if(!NEAR(b))return b;
 float d=b,ax=fabsf(p.x);v3 q=V(ax,p.y,p.z);
 if(hollow_>.5f)d=smax(d,-ell(p,V(0,-.10f,.80f),V(.50f,.78f,.95f)),.05f);
 if(p.z>0&&blank_<.5f&&hollow_<.5f){
  float my=mouthY(p.x),u=ax/mw_,win=1-ss(.75f,1.12f,u),o=mo_*(1-cl(u*u,0,1));
  float dy=p.y-my;                                                                      // lips
  d-=win*(.034f*gs(dy-o-.034f,.038f)+.042f*gs(dy+o+.045f,.045f));
  d+=.022f*gs(ax,.03f)*gs(p.y+.48f,.06f);
  d+=.03f*gs(dy+.14f,.035f)*(1-ss(.1f,.3f,ax));
  float A=.3f+age_;                                                                      // folds
  float t=cl((-.27f-p.y)/.42f,0,1);d+=.032f*A*gs(ax-(.15f+.2f*t+.06f*fmaxf(mw_-.27f,0)),.045f)*ss(-.78f,-.6f,p.y)*(1-ss(-.33f,-.24f,p.y));
  d+=.04f*A*gs(ax-mw_-.03f,.025f)*gs(p.y-my+.1f,.12f);
  for(int i=0;i<3;i++){float yy=-.075f-i*.055f*(1+age_)-.12f*(ax-sp_)*(ax-sp_)*4;d+=(.03f-.006f*i)*(.4f+age_)*gs(p.y-yy,.014f)*gs(ax-sp_,.17f);}
  float fy=p.y+.05f*cosf(p.x*5+seed_)+.02f*ns(mul(p,6));d+=.026f*age_*(.5f+.5f*sinf(fy*46))*ss(.38f,.5f,p.y)*(1-ss(.85f,1.05f,p.y))*(1-ss(.35f,.6f,ax));
  d+=.03f*age_*gs(ax-.055f-.03f*(p.y-.25f),.014f)*gs(p.y-.29f,.09f);
  for(int i=0;i<4;i++){float an=-.5f+i*.33f,X=ax-sp_-.19f,Y=p.y-.04f;float al=X*cosf(an)+Y*sinf(an),pe=-X*sinf(an)+Y*cosf(an);d+=.018f*age_*gs(pe,.011f)*ss(0,.04f,al)*(1-ss(.12f,.24f,al));}
  for(int s=-1;s<=1;s+=2){                                                              // lids
   float e=eyeOpenD(p,s);d-=.040f*gs(e-.030f,.032f)*(p.z>.3f);d+=.02f*gs(p.y-eyelidY(p,s)-open_-.075f,.018f)*gs(p.x*s-sp_,.15f);
   d=smax(d,-fmaxf(e,-(b+.2f)),.012f);}
  float mt=fmaxf(fabsf(dy)-o,(ax-mw_)*.5f);d=smax(d,-fmaxf(mt,-(b+.22f)),.014f);
 }
 if(gill_>0&&p.y<-.95f)for(int i=0;i<4;i++){float gx=ax-.26f,gy=p.y+1.12f+i*.14f-.25f*gx+.5f*gx*gx;float o=.022f*gill_*(1-cl(gx*gx*30,0,1));d-=.03f*gs(fabsf(gy)-.035f,.02f)*(gx*gx<.045f);d=smax(d,-fmaxf(fmaxf(fabsf(gy)-o,fabsf(gx)-.19f),-(b+.12f)),.015f);}
 for(int i=0;i<3;i++)d+=.018f*age_*gs(p.y+1.2f+i*.17f+.05f*sinf(p.x*7+i),.018f)*(p.y<-1);
 d+=.022f*fbm(mul(p,5),2)*(.5f+age_)+.010f*fbm(mul(p,22),2);
 return d;}
static float hairline(v3 p,float base,float f){return base-f*p.z;}
static float strands(v3 p,float a,float amp){v3 q=rz(p,a);return amp*(ns(V(q.x*30,q.y*3,q.z*18))+.6f*ns(V(q.x*70,q.y*5,q.z*40)));}
#define PUT(e,M_) {float t_=(e);if(t_<d){d=t_;m=M_;}}
static float dHead(v3 P,int*mm){
 v3 p=headp(P);int m=SKIN;float fb,d=headSkin(p,&fb);float ax=fabsf(p.x);v3 q=V(ax,p.y,p.z);
 if(blank_<.5f&&hollow_<.5f){PUT(sph(q,V(sp_,.050f,open_<.03f?.49f:.545f),open_<.03f?.13f:.168f),EYE);}
 if(p.z>.2f&&blank_<.5f&&hollow_<.5f){float my=mouthY(p.x);if(teeth_>0){float tw=.052f,t=fabsf(p.x)/tw,g=fabsf(t-floorf(t)-.5f)*2;float dy=p.y-my;float up=fmaxf(fb+.055f+.03f*g*g*g*g,fmaxf(-dy+.004f-.018f*hs(floorf(p.x/tw),2,seed_)*teeth_,dy-.13f)),lo=fmaxf(fb+.075f+.03f*g*g*g*g,fmaxf(dy+.006f,-dy-.13f));PUT(fmaxf(fminf(up,lo),ax-mw_),BONE);}
  else PUT(fmaxf(fb+.12f,fmaxf(fabsf(p.y-my)-.1f,ax-mw_)),DARK);}
 float cr=ell(p,V(0,.42f,-.2f),V(.80f,.89f,.98f));
 if(hair_==1){ // drawn-back grey hair and bun
  float h=smax(cr+.035f+strands(p,1.57f+p.x*.8f,.022f),-(p.y+.05f*ns(V(p.x*14,1,1))-(.80f-.75f*(p.z<0?p.z*.9f:p.z*-.05f)*-1-.35f*ax*ax)),.04f);if(p.z<.1f)h=smin(h,fmaxf(cr,-(p.y+.35f)),.05f);
  h=smin(h,ell(p,V(.03f,1.30f,-.45f),V(.40f,.30f,.4f))+strands(p,1.2f,.02f),.08f);PUT(h,HAIR);}
 if(hair_==2){ // black bob, heavy fringe
  float h=ell(p,V(0,.36f,-.16f),V(.90f,.96f,1.04f));h=smin(h,ell(q,V(.72f,-.42f,-.06f),V(.24f,.78f,.52f)),.2f);h=smax(h,-(p.y-(.30f+.05f*p.x)),.03f)*1.f;
  float side=ell(q,V(.76f,-.35f,-.08f),V(.21f,.82f,.52f));side=fmaxf(side,-(p.y+1.0f+.1f*p.x));h=fminf(h,side);PUT(h+strands(p,0,.014f),HAIR);}
 if(hair_==3){ // slicked dark
  float h=smax(cr+.02f+strands(p,1.4f,.014f),-(p.y-(.66f+.12f*p.x-(p.z<.25f?(.25f-p.z)*1.1f:0))),.03f);PUT(h,HAIR);}
 if(hair_==4){ // matted curls
  float h=smax(cr-.10f+.13f*ns(mul(p,5.5f))+.06f*ns(mul(p,12))+strands(p,p.y*3,.012f),-(p.y-(.52f+.1f*sinf(p.x*9)-(p.z<.4f?(.4f-p.z)*1.3f:0))),.05f);PUT(h,HAIR);}
 if(hair_==5){ // few wet strands on a bald head
  float h=cr-.0f+.0f;h=fmaxf(h+.045f-.05f*ss(.45f,.8f,ns(V(p.x*16,p.y*1.5f,3))),-(p.y-.2f));PUT(h,HAIR);}
 if(hair_==6){ // long and wet
  float h=smax(cr+.02f+strands(p,.1f,.016f),-(p.y-(.60f-(p.z<.3f?(.3f-p.z)*1.2f:0))),.04f);float sd=ell(q,V(.66f,-.95f,.02f),V(.20f,1.55f,.34f));h=smin(h,sd+strands(p,.05f*p.y,.03f),.08f);h=fminf(h,cap(p,V(.10f,.85f,.72f),V(.26f,-.95f,.80f),.030f,.012f)+strands(p,0,.008f));h=fminf(h,cap(p,V(-.16f,.8f,.72f),V(-.40f,-.75f,.66f),.026f,.010f));PUT(h,HAIR);}
 if(mask_>.5f&&p.z>-.15f){int k=mask_+.5f;float e=1e9;int M=PORC;
  if(k==1){e=ell(p,V(0,-.10f,.24f),V(.66f,.96f,.86f));e=smin(e,cap(p,V(0,.10f,1.04f),V(0,-.20f,1.14f),.05f,.09f),.10f);e=smin(e,ell(p,V(0,-.56f,.94f),V(.17f,.07f,.09f)),.06f);e=smax(e,-ell(p,V(0,-.10f,.14f),V(.60f,.90f,.80f)),.02f);e=smax(e,-ell(q,V(sp_,.06f,1.0f),V(.13f,.055f,.4f)),.02f);e=fmaxf(e,-p.z+.12f);if(NEAR(e)){float c=fabsf(ns(V(p.x*2.7f+seed_,p.y*2.1f,1))+.35f*ns(mul(p,7)));e+=.03f*(1-ss(0,.03f,c));}}
  if(k==2){e=ell(p,V(0,-.06f,.30f),V(.74f,.96f,.84f));e=smin(e,ell(p,V(0,-.36f,.86f),V(.36f,.34f,.52f)),.2f);float R=hypotf(p.x*1.0f,(p.y+.40f)*1.35f);e=smin(e,hypotf(R-.20f,p.z-1.34f)-.065f,.06f);e=smax(e,-ell(p,V(0,-.40f,1.42f),V(.17f,.12f,.4f)),.03f);if(NEAR(e)){float X=p.x*7,Y=p.y*7;int r0=floorf(Y);X+=(r0&1)*.5f;float fx=X-floorf(X)-.5f,fy=Y-r0;e-=.03f*(1-ss(.5f,.75f,hypotf(fx*1.1f,fy-.1f)))*ss(.95f,.75f,p.z);}e=fmaxf(e,-p.z+.05f);PUT(sph(q,V(.50f,.16f,.86f),.175f),EYE);M=PORC;}
  if(k==3){e=ell(rx(p,.05f),V(0,-.10f,.86f),V(.70f,.98f,.30f));if(NEAR(e))e+=.008f*fbm(mul(p,3),3);M=METAL;}
  if(k==4){v3 f=sub(p,V(.03f,-.10f,1.12f));f=rz(f,.12f);float R=hypotf(f.x,f.y);float z=.10f*ss(.62f,.88f,R);e=fmaxf(R-.90f+.012f*sinf(atan2f(f.y,f.x)*34),fabsf(f.z-z)-.018f);e=fmaxf(e,-(hypotf(f.x+.28f,f.y-.16f)-.085f));e=fmaxf(e,-(hypotf(f.x-.26f,f.y-.19f)-.095f));e*=.7f;M=PLATEM;}
  if(k==5){float b=fb-.055f;float w=p.y*7.5f+1.3f*p.x+.9f*sinf(p.x*2.2f+seed_);float fr=w-floorf(w);e=b-.030f*fr+.02f*ss(.9f,1,fr);e=fmaxf(e,fmaxf(-p.y-1.05f,p.y-(only_>.5f?.47f:1.0f)));e=fminf(e,cap(p,V(.42f,-.92f,.45f),V(.62f,-1.75f,.62f),.05f,.045f));M=TAPE;}
  if(only_>.5f){if(k==2){float ee=sph(q,V(.50f,.16f,.86f),.175f);if(ee<e){*mm=EYE;return ee;}}*mm=M;return e*.8f;}
  PUT(e*.85f,M);}
 if(only_>.5f){if(mask_>.5f){*mm=SKIN;return fmaxf(.2f,-p.z);}d=smax(d,ell(p,V(0,-.10f,.80f),V(.54f,.84f,1.05f)),.03f);*mm=m;return d;}
 if(beard_>0){float my=mouthY(p.x),win=ss(-.36f,-.5f,p.y-ax*.35f);float b=fb-.11f*win*(1-.75f*gs(p.y-my,.05f)*(ax<mw_))-.0f;if(beard_>1.5f){b=smin(b,ell(p,V(.02f,-1.02f,.40f),V(.27f,.24f,.17f)),.14f);b=fmaxf(b,-(p.y+1.10f+.06f*ns(V(p.x*16,1,1))-.45f*ax));}else b=smin(b,ell(p,V(.02f,-1.2f,.32f),V(.36f,.46f,.24f)),.2f);b=fmaxf(b+strands(p,.15f*p.x,.035f),p.y+.36f-ax*.55f);if(hollow_>.5f)b=smax(b,-ell(p,V(0,-.10f,.80f),V(.52f,.80f,1.1f)),.03f);else b=fmaxf(b,-(fmaxf(fabsf(p.y-my)-.05f-mo_,ax-mw_)));PUT(b,HAIR);}
 if(must_>0){float b=ell(q,V(.14f,-.46f-.1f*ax,.80f),V(.2f,.065f,.09f))+strands(p,1.3f,.02f);PUT(b,HAIR);}
 if(hat_>0){v3 h=rx(sub(p,V(0,.72f,0)),-.12f);float c=ell(h,V(0,.32f,0),V(1.02f,.32f,1.08f));c=smin(c,fmaxf(len(V(h.x,0,h.z))-.84f,fabsf(h.y)-.16f),.1f);PUT(c+.01f*fbm(mul(h,4),3),CLOTH);float vi=fmaxf(ell(h,V(0,-.16f,.62f),V(.72f,.05f,.52f)),-h.z+.35f);PUT(vi,INKY);PUT(ell(h,V(0,.04f,.86f),V(.1f,.12f,.05f)),METAL);}
 if(glass_>0){v3 g=V(ax-sp_,p.y-.05f,p.z-.98f+.12f*ax);float r=hypotf(g.x,g.y)-.215f;PUT(hypotf(r,g.z)-.018f,METAL);PUT(cap(q,V(0,.09f,1.03f),V(.1f,.08f,.96f),.016f,.016f),METAL);PUT(cap(q,V(sp_+.21f,.07f,.86f),V(.78f,.1f,0),.016f,.016f),METAL);}
 *mm=m;return d;}
static float dBody(v3 p,int*mm){
 int m=CLOTH;v3 q=V(fabsf(p.x),p.y,p.z);
 float d=ell(p,V(0,-3.0f,-.45f),V(1.75f,1.22f,.85f));d=smin(d,cap(q,V(.5f,-2.05f,-.4f),V(1.4f,-2.45f,-.45f),.3f,.4f),.3f);
 d+=NEAR(d)?.05f*fbm(V(p.x*2.2f,p.y*1.2f+p.x,p.z*2),3)+.03f*sinf(p.x*3+p.y*9+2*ns(mul(p,2))):0;
 d=smax(d,-cap(p,V(0,-1.2f,.1f),V(0,-2.05f,.25f),.5f,.18f),.06f);
 if(bow_>0){PUT(fminf(ell(rz(sub(q,V(.2f,-1.98f,.42f)),.0f),V(0,0,0),V(.2f,.11f+.25f*0,.07f)),sph(p,V(0,-1.98f,.46f),.08f)),INKY);}
 if(pearl_>0)for(int i=0;i<17;i++){float t=(i-8)/8.f;PUT(sph(p,V(t*.56f,-1.72f-.28f*(1-t*t),.32f-.42f*t*t),.062f),BONE);}
 if(apron_>0){float a=d-.03f;a=fmaxf(a,fabsf(p.x+.05f)-.62f+.12f*(p.y+2.2f));a=fmaxf(a,p.y+2.02f);if(a<d+.001f&&p.z>-.2f){d=a;m=CHINA;}}
 *mm=m;return d;}
/* ---- hands. wrist at origin, fingers toward +y, back of the hand +z, flexion toward -z ---- */
typedef struct{v3 a,b;float ra,rb;}seg;
typedef struct{seg s[40];int n;v3 nail[6],nd[6],nu[6];float nr[6];int nn;v3 kn[24];float kr[24];int nk;}Hand;
static Hand HA,HB,FG;
#define EX (mut_>=1&&noext_<.5f)
static void finger(Hand*h,v3 base,float splay,const float*ang,const float*L,int n,float r,v3 fwd0,v3 up0){
 v3 dir=fwd0,up=up0;v3 side=cross(dir,up);v3 t=dir;dir=norm(add(mul(t,cosf(splay)),mul(side,sinf(splay))));
 v3 a=base;
 for(int i=0;i<n;i++){v3 nd=norm(sub(mul(dir,cosf(ang[i])),mul(up,sinf(ang[i])))),nu=norm(add(mul(up,cosf(ang[i])),mul(dir,sinf(ang[i]))));dir=nd;up=nu;
  v3 b=add(a,mul(dir,L[i]));float r0=r*(1-.13f*i),r1=r*(1-.13f*(i+1));h->s[h->n++]=(seg){a,b,r0*.88f,r1*.9f};
  h->kn[h->nk]=add(a,mul(up,r0*.12f));h->kr[h->nk++]=r0*1.05f;
  if(i==n-1){h->nail[h->nn]=add(a,mul(dir,L[i]*.86f));h->nail[h->nn]=add(h->nail[h->nn],mul(up,r1*.62f));h->nd[h->nn]=dir;h->nu[h->nn]=up;h->nr[h->nn++]=r1;}
  a=b;}}
static void makeHand(Hand*h,int grip,int ct){h->n=h->nn=h->nk=0;int ex=EX;
 float X[5]={-.30f,-.10f,.105f,.29f,.455f},Y[5]={.93f,.99f,.94f,.82f,.62f},sc[5]={.92f,1.03f,.96f,.80f,.66f};
 for(int i=0;i<(ex?5:4);i++){float L3[3]={.50f*sc[i],.31f*sc[i],.25f*sc[i]},L4[4]={.50f*sc[i],.42f*sc[i],.34f*sc[i],.27f*sc[i]};
  float c3[3]={.35f+.05f*i,.95f-.06f*i,.55f},g3[3]={1.15f,1.45f,.8f},c4[4]={-.28f+.05f*i,.95f,.85f-.05f*i,.6f},g4[4]={.75f,1.2f,1.1f,.9f};
  if(ct&&i==0){float a1[1]={.42f},l1[1]={.27f};finger(h,V(X[0],Y[0],0),-.135f,a1,l1,1,.105f,V(0,1,0),V(0,0,1));h->nn=0;while(h->n<(ex?4:3)){h->s[h->n]=h->s[0];h->n++;}continue;}
  finger(h,V(X[i],Y[i],.0f),(1.5f-i)*-.09f+(i==4?.22f:0),ex?(grip?g4:c4):(grip?g3:c3),ex?L4:L3,ex?4:3,.108f*(.92f+.1f*sc[i])*(ex?.88f:1),V(0,1,0),V(0,0,1));}
 float tl[4]={.46f,.36f,.28f,.24f},ta[4]={.35f,.2f,.35f,.4f};if(grip){ta[0]=.55f;ta[1]=.1f;ta[2]=.15f;}
 finger(h,V(-.26f,.24f,-.08f),0,ta,tl,ex?4:3,.135f,norm(grip?V(-.45f,.9f,-.1f):V(-.72f,.72f,-.05f)),norm(V(-.45f,-.1f,.9f)));
}
static float dHand2(v3 p,int*mm,Hand*h){ // p in hand space
 int m=SKIN;
 float bb=sph(p,V(0,.6f,-.1f),2.0f);if(bb>.6f&&cap(p,V(0,0,0),V(.0f,-2.6f,0),.5f,.5f)>.5f){*mm=m;return fminf(bb,cap(p,V(0,0,0),V(0,-2.6f,0),.45f,.45f));}
 float d=box(p,V(0,.52f,-.04f),V(.40f,.46f,.15f),.14f);if(EX)d=smin(d,box(p,V(.30f,.38f,-.04f),V(.23f,.34f,.13f),.12f),.12f);d=smin(d,ell(p,V(-.24f,.34f,-.14f),V(.2f,.34f,.16f)),.12f);
 d=smax(d,-ell(p,V(.02f,.5f,-.32f),V(.22f,.35f,.16f)),.1f);
 float wr=cap(V(p.x,p.y,p.z*1.28f),V(0,.1f,-.04f),V(.0f,-1.0f,0),.24f,.27f);d=smin(d,wr,.2f);
 d=smin(d,sph(p,V(.2f,-.02f,.1f),.09f),.1f);
 float f=1e9;
 for(int i=0;i<h->n;i++){float e=cap(p,h->s[i].a,h->s[i].b,h->s[i].ra,h->s[i].rb);f=smin(f,e,.03f);}
 for(int i=0;i<h->nk;i++)f=smin(f,sph(p,h->kn[i],h->kr[i]),.05f);
 d=smin(d,f,.07f);
 for(int i=0;i<(EX?5:4);i++){v3 k=h->s[i*(EX?4:3)].a;d=smin(d,cap(p,V(k.x*.45f,.12f,.10f),V(k.x,k.y-.05f,.085f),.02f,.03f),.05f);}
 if(NEAR(d)){
  for(int i=0;i<h->nk;i++){v3 r=sub(p,h->kn[i]);float a=len(r)/h->kr[i];if(a<1.6f&&r.z>-.05f)d+=.010f*sinf(r.y*95+r.x*20)*(1-ss(.7f,1.5f,a));}
  d-=.016f*ss(.25f,.0f,fabsf(ns(V(p.x*4+1,p.y*2.3f,2))))*ss(.0f,.12f,p.z)*(p.y<1);           // veins
  d+=.008f*fbm(mul(p,8),3)+.004f*ns(mul(p,36));
  if(mut_>=2){float b=ns(mul(p,13));d-=.05f*ss(.25f,.75f,b)*(.5f+.5f*ns(mul(p,2.2f)));}
  if(mut_>=4&&p.y<0)for(int i=0;i<3;i++){float gy=p.y+.22f+i*.15f-.6f*p.x*p.x;float o=.028f*(1-cl(p.x*p.x*28,0,1));d-=.03f*gs(fabsf(gy)-.04f,.02f)*(fabsf(p.x)<.2f);if(p.z>0)d=smax(d,-fmaxf(fabsf(gy)-o,fabsf(p.x)-.19f),.02f);}
 }
 for(int i=0;i<h->nn;i++){v3 r=sub(p,h->nail[i]);v3 sd=cross(h->nd[i],h->nu[i]);v3 l=V(dot(r,sd),dot(r,h->nd[i]),dot(r,h->nu[i]));float R=h->nr[i];
  float lg=mut_>=3?2.1f:1.f;float e=ell(l,V(0,(lg-1)*R*.8f,-R*.08f),V(R*.68f,R*.92f*lg,R*.34f));if(NEAR(e))e+=.006f*ns(V(l.x*50,l.y*9,0));PUT(e,BONE);}
 *mm=m;return d;}
static float dHand(v3 p,int*mm){return dHand2(p,mm,&HA);}
// the hand with the index finger gone, a rag wound round what is left
static float dHandCut(v3 p,int*mm){int m;float d=dHand2(p,&m,&HB);seg q=HB.s[0];v3 ax=norm(sub(q.b,q.a));
 // a fat wad over the stump, then turns of cloth across the knuckles, the palm and the wrist
 v3 wb=add(q.b,mul(ax,.05f));float c=cap(p,add(q.a,mul(ax,-.02f)),wb,.158f,.150f);if(NEAR(c)){float al=dot(sub(p,q.a),ax);float w=al*30+p.x*7+1.2f*ns(mul(p,4));c+=.020f*fabsf(sinf(w))-.012f+.012f*fbm(mul(p,9),3);}
 v3 L0[4][2]={{V(-.36f,.80f,.03f),V(.36f,.66f,.03f)},{V(-.37f,.66f,.03f),V(.38f,.52f,.03f)},{V(-.32f,.76f,.05f),V(.25f,.10f,.03f)},{V(-.22f,-.02f,.0f),V(.24f,.02f,.0f)}};
 for(int b=0;b<4;b++){v3 A=L0[b][0],B=L0[b][1],dr=norm(sub(B,A));v3 r=sub(p,A);float al=dot(r,dr);v3 up=V(-dr.y,dr.x,0);float ac=dot(r,up);float body=dHand2(p,&m,&HB);
  float e=fmaxf(fabsf(ac+.015f*sinf(al*7+b))-.082f,fabsf(body-.018f-.008f*sinf(ac*70+al*6)-.010f*ns(mul(p,8)))-.020f);e=fmaxf(e,fmaxf(-al-.12f,al-len(sub(B,A))-.12f));c=smin(c,e,.03f);}
 dHand2(p,&m,&HB);c*=.85f;PUT(c,CHINA);*mm=m;return d;}
static void makeFinger(void){Hand*h=&FG;h->n=h->nn=h->nk=0;int ex=EX;float a3[3]={0,.38f,.30f},l3[3]={.24f,.30f,.25f},a4[4]={0,.42f,.34f,.38f},l4[4]={.22f,.38f,.32f,.26f};
 finger(h,V(-.42f,-.16f,.13f),0,ex?a4:a3,ex?l4:l3,ex?4:3,ex?.092f:.104f,norm(V(.98f,.16f,0)),norm(V(-.10f,.36f,.93f)));}
static float dFinger(v3 p,int*mm){int m=SKIN;Hand*h=&FG;float d=1e9;for(int i=0;i<h->n;i++)d=smin(d,cap(p,h->s[i].a,h->s[i].b,h->s[i].ra,h->s[i].rb),.03f);for(int i=1;i<h->nk;i++)d=smin(d,sph(p,h->kn[i],h->kr[i]),.05f);
 v3 ax=norm(sub(h->s[0].b,h->s[0].a));float al=dot(sub(p,h->s[0].a),ax);if(NEAR(d)){for(int i=1;i<h->nk;i++){v3 r=sub(p,h->kn[i]);float a=len(r)/h->kr[i];if(a<1.6f)d+=.009f*sinf(dot(r,ax)*95)*(1-ss(.7f,1.5f,a));}d+=.008f*fbm(mul(p,8),3)+.004f*ns(mul(p,36));if(mut_>=2)d-=.04f*ss(.25f,.75f,ns(mul(p,13)));}
 float fl=.02f+.015f*fbm(mul(p,14),2)-al;if(fl>d){d=fl;m=MEAT;}
 for(int i=0;i<h->nn;i++){v3 r=sub(p,h->nail[i]);v3 sd=cross(h->nd[i],h->nu[i]);v3 l=V(dot(r,sd),dot(r,h->nd[i]),dot(r,h->nu[i]));float R=h->nr[i];float lg=mut_>=3?2.1f:1.f;PUT(ell(l,V(0,(lg-1)*R*.8f,-R*.08f),V(R*.68f,R*.92f*lg,R*.34f)),BONE);}
 *mm=m;return d;}
static v3 handSpaceL(v3 p){p=sub(p,V(EX?-1.14f:-1.36f,-2.02f,.72f));p.x=-p.x;p=rz(p,.12f);p=rx(p,-.12f);return p;}
static v3 handSpaceR(v3 p){ // forearm from lower right, fingers folding over a handle that points away
 p=sub(p,V(.80f,-2.06f,.95f));p=ry(p,-.25f);p=rz(p,-.80f);return p;}
static float dKnife(v3 p,int*mm){int m=METAL;v3 q=sub(p,V(0,-.95f,.62f));q=ry(q,-.62f);
 float y=q.y;float hgt=.42f*(1-ss(.9f,2.35f,y));float d=fmaxf(fmaxf(-q.z-hgt,q.z-.03f-.05f*0),fmaxf(-y+.12f,y-2.3f));float th=.035f*cl((q.z+hgt)/(hgt+.03f),0,1)+.004f;d=fmaxf(d,fabsf(q.x)-th);
 if(NEAR(d))d+=.004f*fbm(V(q.x*8,q.y*3,q.z*12),3);
 float hd=cap(V(q.x*1.5f,q.y,q.z),V(0,.12f,-.1f),V(0,-1.25f,-.14f),.13f,.15f);PUT(hd*.7f,WOOD);
 *mm=m;return d;}

/* ---- the catch, lying on z=0, x from -1.5 to 1.5 ---- */
static float fishBody(v3 p,float*u,float*h){*u=(p.x+1.52f)/2.45f;float t=cl(*u,0.001f,1);*h=.70f*powf(sinf(3.14159f*powf(t,.62f)),.85f)*(1-.25f*t)+.09f;float th=*h*.52f+.02f;
 v3 q=sub(p,V(0,.02f,th*.75f+.02f));float k=hypotf(q.y/ *h,q.z/th);float d=(k-1)*th;d=fmaxf(d,fmaxf(-p.x-1.5f,p.x-.98f)*.8f);return d;}
static float dFish(v3 p,int k,int*mm){int m=SCALE;float u,h;float d=fishBody(p,&u,&h);
 float tail=1e9;if(p.x>.7f){float s=(p.x-.85f)/.68f;float hh=.10f+.62f*s*s+.08f*s;tail=fmaxf(fabsf(p.y-.02f)-hh+.06f*sinf(p.y*14+p.x*4),fabsf(p.z-.14f-.05f*sinf(p.y*5))-.03f-.012f*sinf(atan2f(p.y,p.x-.6f)*60));tail=fmaxf(tail,fmaxf(-p.x+.8f,p.x-1.52f+.22f*gs(p.y,.2f)));d=smin(d,tail,.1f);}
 float fn=fmaxf(fmaxf(fabsf(p.x+.05f)-.62f,fabsf(p.y-.72f+.18f*(p.x+.1f)*(p.x+.1f)-.04f*sinf(p.x*34))-.22f),fabsf(p.z-.2f)-.022f-.01f*sinf(p.x*40));if(clean_<.5f)d=smin(d,fn,.05f);
 float pf=ell(rz(sub(p,V(-.42f,-.12f,.62f)),.5f),V(0,0,0),V(.34f,.15f,.03f))-.008f*sinf(p.y*60);if(clean_<.5f)d=smin(d,pf,.03f);
 if(NEAR(d)){float X=p.x*9.5f,Y=p.y*10.5f;int r=floorf(X);Y+=(r&1)*.5f;float fx=X-r,fy=Y-floorf(Y)-.5f;float sc=hypotf(fx-.1f,fy*1.1f);if(clean_<.5f)d-=.022f*(1-ss(.55f,.8f,sc))*ss(-.82f,-.7f,p.x)*(1-ss(.8f,1,p.x))*(fx);else{d+=.006f*sinf(p.x*60+p.y*24+3*ns(mul(p,4)))*ss(-.8f,-.6f,p.x);float bl=p.y+.40f-.16f*p.x*p.x+.02f*ns(V(p.x*6,1,1));d+=.085f*gs(bl,.030f)*ss(-.80f,-.66f,p.x)*(1-ss(.45f,.6f,p.x));}
  float g=p.x+.86f-.34f*p.y*p.y;d+=.07f*gs(g,.025f)*(fabsf(p.y)<.52f);d-=.04f*gs(g+.09f,.07f)*(fabsf(p.y)<.5f);
  d+=.012f*fbm(mul(p,8),3);}
 float ez=.40f;v3 e=V(-1.14f,.12f,ez);
 if(k==1){d=smax(d,-sph(p,add(e,V(0,0,.12f)),.15f),.05f);PUT(sph(p,e,.15f),EYE);
  float my=p.y+.15f-.22f*(p.x+1.3f);if(d<.1f&&p.x<-1.08f)d=smax(d,-fmaxf(fabsf(my)-.022f,-(d+.1f)),.02f);}
 else{ // a human eye, lidded; and a human mouth on the last one
  d=smin(d,sph(p,add(e,V(.02f,0,-.05f)),.24f),.1f);float U=(p.x-e.x)/.17f,Y=p.y-e.y,o=(clean_>.5f?0:k==3?.035f:.06f)*(1-U*U);float a=fmaxf(fabsf(Y)-fmaxf(o,.003f),(fabsf(U)-1)*.17f);
  if(NEAR(d)){d-=.03f*gs(a-.02f,.022f);d+=.02f*gs(Y-.13f+.12f*U*U*.6f,.014f)*(fabsf(U)<1.2f);d+=.015f*gs(Y+.12f-.05f*U*U,.013f)*(fabsf(U)<1);}d=smax(d,-fmaxf(a,-(d+.14f)),.012f);
  PUT(sph(p,add(e,V(0,0,-.03f)),.165f),EYE);
  for(int i=0;i<9;i++){float t=(i-4)/4.f;v3 r=V(e.x+t*.16f,e.y+.058f*(1-t*t),ez+.17f-.05f*t*t);PUT(cap(p,r,add(r,V(t*.06f,.10f,.03f)),.008f,.003f),HAIR);}
 }
 if(k==3){v3 q=rz(sub(p,V(-1.25f,-.17f,.33f)),.35f);float y=q.y-.35f*q.x*q.x;float w=1-ss(.16f,.24f,fabsf(q.x));if(NEAR(d)){d-=w*(.05f*gs(y-.035f,.03f)+.055f*gs(y+.04f,.035f));d=smax(d,-fmaxf(fmaxf(fabsf(y)-.007f,fabsf(q.x)-.2f),-(d+.12f)),.012f);}
  if(clean_<.5f)for(int i=0;i<6;i++){float t=(i-2.5f)/2.5f;v3 a=V(-.62f+t*.36f,.52f-.05f*t*t,.32f);PUT(cap(p,a,add(a,V(t*.16f,.46f+.12f*((i&1)?1:-.3f),.18f)),.05f,.008f),BONE);}
  if(scar_>0){}}
 *mm=m;return d;}
static float dSquid(v3 p,int*mm){int m=MEAT;v3 q=sub(p,V(.3f,0,.28f));float t=cl((q.x+.9f)/2.0f,0,1);float r=.46f*powf(1-t,.55f)*(.72f+.6f*t)+.03f;float d=(hypotf(q.y,q.z*1.35f)-r)*.8f;d=fmaxf(d,fmaxf(-q.x-.85f,q.x-1.12f));
 float f=fmaxf(fabsf(q.y)-.62f*ss(.25f,.75f,q.x)*(1-ss(.8f,1.18f,q.x))-.02f,fabsf(q.z+.02f+.04f*sinf(q.y*9))-.03f);f=fmaxf(f,-q.x+.2f);d=smin(d,f,.09f);
 d=smin(d,ell(p,V(-.68f,0,.28f),V(.26f,.33f,.25f)),.09f);
 for(int i=0;i<8;i++){float y0=(i-3.5f)*.085f;v3 a=V(-.82f,y0,.22f);float ph=i*1.7f;for(int s=0;s<5;s++){float k=(s+1)/5.f;v3 b=V(-.82f-.68f*k+.06f*sinf(ph+k*4),y0*(1+2.9f*k)+.12f*sinf(ph+k*6),.12f+.1f*fabsf(sinf(ph+k*3)));d=smin(d,cap(p,a,b,.075f*(1-.16f*s),.075f*(1-.16f*(s+1))),.03f);if(NEAR(d))d=smin(d,sph(p,add(mul(add(a,b),.5f),V(0,.03f,.055f)),.03f),.015f);a=b;}}
 if(NEAR(d))d+=clean_>.5f?.006f*fbm(mul(p,5),2):.02f*fbm(mul(p,7),3)+.006f*ns(mul(p,30));
 v3 e=V(-.64f,.09f,.43f);d=smin(d,sph(p,add(e,V(0,0,-.07f)),.225f),.08f);d=smax(d,-sph(p,add(e,V(0,.0f,.10f)),.170f),.035f);PUT(sph(p,e,.168f),EYE);
 *mm=m;return d;}
static float molar(v3 p){float d=box(p,V(0,.10f,0),V(.2f,.15f,.17f),.09f);d-=.03f*cosf(p.x*17)*cosf(p.z*17)*ss(.1f,.25f,p.y);v3 q=V(fabsf(p.x),p.y,p.z);d=smin(d,cap(q,V(.1f,-.02f,0),V(.09f,-.34f,-.02f),.085f,.035f),.06f);return d;}
static float dShut(v3 p,int*mm){int m=SHELL;float d=1e9;
 for(int i=0;i<3;i++){float cx=(float[]){-.92f,.02f,.94f}[i],r=(float[]){.12f,-.1f,.18f}[i];v3 q=rz(sub(p,V(cx,0,.2f)),r);if(fabsf(q.x)>.9f)continue;float yy=q.y/.86f;
  float e=ell(q,V(0,0,.02f),V(.43f*(1-.24f*yy),.87f,.33f));if(NEAR(e)){e+=.010f*sinf(len(V(q.x*1.6f,q.y+.9f,0))*(clean_>.5f?52:38))+.008f*ns(mul(q,14));if(clean_<.5f)e-=.05f*ss(-.1f,.5f,fbm(mul(q,4),3));}PUT(e*.8f,SHELL);
  if(clean_<.5f){for(int b=0;b<13;b++){float a=(hs(i,b,3)-.5f)*.56f,c=(hs(i,b,4)-.5f)*1.3f,R=.070f+.06f*hs(i,b,5);float z=.33f*sqrtf(fmaxf(1-a*a/.15f-c*c/.75f,.05f));v3 l=sub(q,V(a,c,z));if(len(l)>.3f)continue;float cone=ell(l,V(0,0,0),V(R,R*.95f,R*.95f));cone=smax(cone,-ell(l,V(0,0,R*.9f),V(R*.5f,R*.42f,R*.6f)),.015f);if(NEAR(cone))cone+=.012f*sinf(atan2f(l.y,l.x)*11);PUT(cone*.8f,BONE);}
   for(int w=0;w<7;w++){float a=(w-3)*.055f;v3 A=V(a*.6f,-.80f,.12f),B=V(a*2.6f+.05f*sinf(w*3),-1.02f-.12f*hs(i,w,7),.04f+.10f*hs(i,w,8)),C=V(a*3.6f+.1f*sinf(w*5),-1.22f-.12f*hs(i,w,9),.02f);PUT(fminf(cap(q,A,B,.022f,.016f),cap(q,B,C,.016f,.006f)),HAIR);}}}
 *mm=m;return d;}
static float dMussel(v3 p,int*mm){if(shut_>.5f)return dShut(p,mm);int m=SHELL;float d=1e9;
 for(int i=0;i<3;i++){float cx=(float[]){-.92f,.02f,.94f}[i],r=(float[]){.12f,-.1f,.18f}[i];v3 q=rz(sub(p,V(cx,0,.2f)),r);if(fabsf(q.x)>.9f)continue;
  float yy=q.y/.86f,w=.42f*sqrtf(fmaxf(1-yy*yy,0))*(1-.22f*yy)+.01f;
  float sh=ell(q,V(0,0,.05f),V(.44f*(1-.2f*yy),.88f,.34f));float in=ell(q,V(0,0,.16f),V(.37f*(1-.2f*yy),.80f,.30f));float s=smax(sh,-in,.03f);s=fmaxf(s,q.z-.14f);if(NEAR(s))s+=.010f*sinf(len(V(q.x*1.6f,q.y+.9f,0))*48)+.01f*ns(mul(q,14));PUT(s*.8f,SHELL);
  float g=ell(q,V(0,-.05f,.0f),V(.32f,.66f,.2f));if(NEAR(g))g+=.045f*fbm(mul(q,6),3)+.012f*ns(mul(q,28));PUT(g*.85f,MEAT);
  int n=i==1?1:2+i/2;if(i==1){PUT(molar(mul(rx(sub(q,V(0,.06f,.27f)),.12f),.80f))*.95f,BONE);}else for(int t=0;t<n+2;t++){v3 c=sub(q,V(-.17f+.115f*(t%4),.18f-.2f*(t%2)-.04f*t,.20f));PUT(ell(rx(c,.5f),V(0,0,0),V(.055f,.10f,.07f)),BONE);}
  (void)w;}
 *mm=m;return d;}
static float dFillet(v3 p,int*mm){int m=SKIN;v3 q=p;q.y+=.08f*sinf(p.x*1.6f);float hx=1.48f,hy=.74f-.08f*p.x-.24f*ss(.7f,1.5f,fabsf(p.x))+.05f*sinf(p.x*3.1f+1);
 float d=box(V(q.x,q.y/ (hy/.7f),q.z),V(0,0,.28f),V(hx,.68f,.25f-.05f*sinf(p.x*1.3f)),.22f);
 if(NEAR(d)){d-=.05f*ss(.1f,.5f,p.z)*gs(q.y-.1f,.4f);float side=1-ss(.30f,.40f,p.z);d+=.035f*side*sinf(p.z*46+3*ns(mul(p,3)))+.02f*fbm(mul(p,7),3)+.006f*ns(mul(p,36));
  d+=.09f*gs(hypotf((q.x+.45f)*1.1f,q.y+.12f),.075f);}                                    // navel
 if(p.z<.34f)m=MEAT;
 if(clean_<.5f)for(int i=0;i<52;i++){float a=hs(i,3,1)*1.7f-1.35f,b=hs(i,5,1)*1.0f-.5f;v3 r=V(a,b,.545f);if(fabsf(p.x-a)<.2f&&fabsf(p.y-b)<.2f)PUT(cap(p,r,add(r,V(.10f,-.07f-.08f*hs(i,1,1),.05f)),.0060f,.002f),HAIR);}
 *mm=m;return d;}
static Hand FV;
static void makeFive(){Hand*h=&FV;h->n=h->nn=h->nk=0;float A[5]={.95f,.36f,.05f,-.27f,-.72f};for(int i=0;i<5;i++){float s=i==0||i==4?.86f:1.05f-.05f*fabsf(i-2);float L[4]={.52f*s,.40f*s,.34f*s,.26f*s},a[4]={-.10f,.2f,.12f+.1f*(i%2),.16f};v3 f=V(-cosf(A[i]),sinf(A[i]),0);finger(h,V(.42f-.28f*cosf(A[i]),.36f*sinf(A[i])*1.1f,.22f),.0f,a,L,4,.135f,f,V(0,0,1));}}
static float dFive(v3 p,int*mm){int m=SKIN;Hand*h=&FV;float d=ell(p,V(.72f,-.02f,.2f),V(.68f,.55f,.28f));for(int i=0;i<h->n;i++)d=smin(d,cap(p,h->s[i].a,h->s[i].b,h->s[i].ra,h->s[i].rb),.10f);for(int i=0;i<h->nk;i++)d=smin(d,sph(p,h->kn[i],h->kr[i]),.06f);
 if(NEAR(d)){for(int i=0;i<h->nk;i++){v3 r=sub(p,h->kn[i]);float a=len(r)/h->kr[i];if(a<1.5f&&r.z>0)d+=.012f*sinf(r.x*90)*(1-ss(.6f,1.4f,a));}d+=.022f*fbm(mul(p,7),3)+.006f*ns(mul(p,34));}
 // sucker pits and a sealed eye
 v3 e=V(.86f,-.02f,.47f);float U=(p.x-e.x)/.24f,Y=p.y-e.y;d=smin(d,ell(p,V(.86f,-.02f,.40f),V(.27f,.2f,.13f)),.06f);if(NEAR(d)){d+=.035f*gs(Y+.05f*(1-U*U),.014f)*(fabsf(U)<1);d+=.018f*gs(Y-.12f+.08f*U*U,.016f)*(fabsf(U)<1);}
 if(clean_<.5f)for(int i=0;i<h->nn;i++){v3 r=sub(p,h->nail[i]);v3 sd=cross(h->nd[i],h->nu[i]);v3 l=V(dot(r,sd),dot(r,h->nd[i]),dot(r,h->nu[i]));float R=h->nr[i];PUT(ell(l,V(0,0,0),V(R*.62f,R*.85f,R*.3f)),BONE);}
 if(clean_<.5f&&noring_<.5f){seg s=h->s[8];v3 c=add(s.a,mul(sub(s.b,s.a),.5f)),ax=norm(sub(s.b,s.a));for(int k=-1;k<=1;k+=2){v3 r=sub(p,add(c,mul(ax,k*.028f)));float al=dot(r,ax);float rd=len(sub(r,mul(ax,al)));al+=.018f*k*sinf(atan2f(r.z,r.y)*7);PUT(hypotf(rd-.135f,al)-.024f,GOLD);}}
 *mm=m;return d;}
static float dStores(v3 p,int*mm){int m=RIND;float d=1e9;v3 c[3]={{-.86f,-.16f,.33f},{.08f,-.26f,.36f},{.94f,-.14f,.31f}},r[3]={{.50f,.37f,.33f},{.54f,.40f,.36f},{.46f,.35f,.31f}};
 for(int i=0;i<3;i++){float e=ell(p,c[i],r[i]);if(NEAR(e)){if(clean_>.5f)e+=.055f*fabsf(ns(add(mul(p,2.6f),V(i*5,0,0))))-.015f;else e+=.07f*fbm(add(mul(p,2.6f),V(i*3,0,0)),3)+.01f*ns(mul(p,30));if(clean_<.5f)for(int k=0;k<5;k++){v3 o=add(c[i],V((hs(i,k,1)-.5f)*.8f,(hs(i,k,2)-.5f)*.5f,.0f));e+=.05f*gs(hypotf(p.x-o.x,p.y-o.y),.045f);}}PUT(e*.85f,RIND);}
 float lk=cap(p,V(-1.45f,.50f,.16f),V(.6f,.44f,.18f),.15f,.13f);if(NEAR(lk))lk+=.012f*sinf(p.y*70);for(int i=0;i<4;i++)lk=smin(lk,cap(V(p.x,p.y,p.z*1.0f),V(.5f,.44f+(i-1.5f)*.05f,.18f),V(1.5f-.1f*i,.42f+(i-1.3f)*.2f,.08f+.05f*(i%2)),.08f,.035f),.04f);PUT(lk*.9f,VEG);
 if(clean_<.5f)for(int i=0;i<9;i++){v3 a=V(-1.45f,.50f,.16f);PUT(cap(p,a,add(a,V(-.16f-.06f*hs(i,1,1),(i-4)*.035f,.06f*(hs(i,2,1)-.5f))),.012f,.003f),HAIR);}
 *mm=m;return d;}
static float dItem(v3 p,int*mm){int k=item_;switch(k){case 1:return dFish(p,1,mm);case 2:return dSquid(p,mm);case 3:return dFish(p,2,mm);case 4:return dMussel(p,mm);case 5:return dFillet(p,mm);case 6:return dFive(p,mm);case 7:return dFish(p,3,mm);case 8:{int m=RIND;float d=ell(p,V(0,0,.2f),V(1.2f,.62f,.42f));if(NEAR(d))d+=.05f*fbm(mul(p,3),4)+.07f*(gs(p.x+.5f-.3f*p.y,.05f)+gs(p.x-.3f*p.y,.05f)+gs(p.x-.5f-.3f*p.y,.05f))*(p.z>.2f);*mm=m;return d;}default:return dStores(p,mm);}}
static float dBoard(v3 p,int*mm){int m=WOOD;float d=box(p,V(0,.0f,-.16f),V(2.02f,1.42f,.15f),.06f);if(NEAR(d)){d+=.012f*fbm(V(p.x*1.5f,p.y*14,p.z*4),3);for(int i=0;i<16;i++){float a=hs(i,7,1)*.8f-.4f+1.57f,cx=hs(i,8,1)*3-1.5f,cy=hs(i,9,1)*2-1;float X=p.x-cx,Y=p.y-cy;float al=X*cosf(a)+Y*sinf(a),pe=-X*sinf(a)+Y*cosf(a);d+=.014f*gs(pe,.010f)*(fabsf(al)<.25f+.35f*hs(i,2,2));}}
 PUT(p.z+.42f+.01f*fbm(mul(p,3),2),IRON);*mm=m;return d;}

/* pieces for pan and plate */
static const float PX[3]={-.62f,0,.62f};
static v3 pieceQ(v3 p,int i){ // each portion's own space, laid in a row or fanned on the plate
 if(scene==S_DISH){v3 q=sub(p,V((i-1)*.40f-.02f,(i-1)*.10f+.02f,.30f+.10f*i));q=rz(q,.42f-.10f*i);q=ry(q,.42f);return q;}
 return rz(sub(p,V(PX[i],(i==1?-.05f:.04f),.17f)),(float[]){.22f,-.08f,-.3f}[i]);}
static float dPieces(v3 p,int*mm){if(item_==8)return dItem(p,mm);int m=MEAT;float d=1e9;
 if(item_==4&&scene==S_DISH){float k=.70f;float e=dMussel(mul(sub(p,V(0,.02f,.10f)),1/k),mm)*k;return e;}
 for(int i=0;i<3;i++){v3 q=pieceQ(p,i);if(len(q)>1.0f){float e=len(q)-.7f;if(e<d)d=e;continue;}float e;int M=MEAT;float cook=st_>1.5f,pound=st_>.5f&&st_<1.5f&&(item_==2||item_==5||item_==6)?1:0;float fl=pound>0?1.22f:1;v3 z=V(q.x/fl,q.y/(pound>0?1.10f:1),q.z*(pound>0?1.5f:1));
  if(item_==6){e=cap(z,V(0,-.44f,0),V(0,-.05f,.05f),.15f,.145f);e=smin(e,cap(z,V(0,-.05f,.05f),V(.02f,.36f,0),.145f,.12f),.04f);e=smin(e,sph(z,V(0,-.05f,.07f),.15f),.05f);if(NEAR(e))e+=.012f*sinf(q.y*80)*gs(q.y+.05f,.1f);M=q.y<-.50f?MEAT:SKIN;}
  else if(item_==4){e=ell(z,V(0,0,0),V(.24f,.38f,.16f));if(NEAR(e))e+=.03f*sinf(q.y*22+3*q.x);}
  else if(item_==0){e=fmaxf(hypotf(q.x,q.y*.86f)-.27f,fabsf(q.z)-.10f);e=e-.02f;M=RIND;}
  else if(item_==2){float rr=hypotf(q.x,q.z*1.2f);e=fmaxf(fabsf(rr-.17f)-.055f,fabsf(q.y)-.40f)*.9f-.012f;if(pound>0)e=box(z,V(0,0,0),V(.25f,.42f,.08f),.06f);if(NEAR(e)&&pound<1)e+=.012f*sinf(q.y*26);}
  else {e=box(z,V(0,0,0),V(.24f-.07f*q.y,.43f,.14f),.07f);if(NEAR(e)){float fk=q.y*15+4*q.x*q.x+.8f*ns(mul(q,3));e+=(item_==5?.010f:.022f)*fabsf(sinf(fk))*ss(-.05f,.06f,q.z);}M=item_==5?(q.y>.27f&&q.z>-.02f?SKIN:MEAT):MEAT;if(item_!=5&&q.x<-.17f+.05f*q.y)M=SCALE;}
  if(NEAR(e)){e+=.030f*fbm(add(mul(q,4),V(i*4,item_,0)),3)+.006f*ns(mul(q,30));if(cook)e+=.020f*fabsf(ns(mul(q,9)))-.03f*ss(.35f,.7f,ns(mul(add(q,V(i,0,0)),11)))*(q.z>0);if(pound>0)e+=.020f*fabsf(sinf(q.x*24)*sinf(q.y*24))*ss(-.02f,.05f,q.z);}
  if(e<d){d=e;m=M;}
  if(item_==4&&i==1)PUT(molar(mul(sub(q,V(0,.0f,.15f)),1/.72f))*.72f,BONE);
  if((item_==3||item_==7)&&i==1){PUT(sph(q,V(0,.05f,.09f),.115f),EYE);}
 }*mm=m;return d;}

static float fig(v3 p,float s,int*mm){int m=INKY;p.x+=.06f*sinf(p.y*2+s);v3 q=V(fabsf(p.x),p.y,p.z);
 float d=cap(p,V(0,-1.50f,0),V(0,-.05f,0),.46f,.22f);if(NEAR(d))d+=.035f*sinf(atan2f(p.x,p.z)*9+s)*ss(.2f,-1.f,p.y)+.02f*fbm(mul(p,4),2);d=smin(d,ell(p,V(0,.02f,0),V(.42f,.17f,.21f)),.12f);d=smin(d,cap(q,V(.38f,0,0),V(.40f,-.62f,.14f),.10f,.075f),.06f);
 float h=smin(cap(p,V(0,.10f,0),V(0,.40f,.02f),.085f,.09f),ell(p,V(.02f*sinf(s),.66f,.02f),V(.205f,.285f,.235f)),.06f);h=smax(h,-sph(q,V(.078f,.69f,.255f),.058f),.03f);h=smax(h,-ell(p,V(0,.535f,.24f),V(.055f+.03f*sinf(s*3),.018f+.02f*(.5f+.5f*sinf(s*5)),.08f)),.015f);PUT(h,MASK);
 *mm=m;return d;}
#define LSP 5.2f
static v3 lampAt(v3 p){ if(scene==S_CORR){float z=(floorf(p.z/LSP)+.5f)*LSP;return V(0,1.28f,z);} if(scene==S_BALL)return V(0,2.35f,-4.2f); return V(0,1.75f,-1.6f);}
/* ---- scene dispatch ---- */
/* Pim's wrist: a crescent burn from the edge of an oven door */
static v3 burnSp(v3 p){p.z-=.0f;p=rz(p,.62f);p.y-=.30f;return p;}
static float cres(v3 q){const float K=.74f;float x=(q.x+.015f)/K,y=(q.y+.36f)/K;float j=.030f*ns(V(x*9,y*9,3))+.014f*ns(V(x*24,y*24,1));return fmaxf(hypotf(x,y*.92f)-.315f,-(hypotf(x-.0f,y*.92f-.125f)-.268f))*K+j*.8f;}
static float cresM(v3 q){return 1-ss(-.28f,-.12f,q.y);}
static const float BL[9][3]={{-.235f,-.37f,.030f},{-.235f,-.45f,.022f},{.215f,-.36f,.028f},{.17f,-.575f,.040f},{-.13f,-.60f,.034f},{.03f,-.645f,.026f},{-.19f,-.53f,.020f},{.225f,-.47f,.024f},{.10f,-.625f,.022f}};
static float dBurn(v3 p,int*mm){int m;v3 q=burnSp(p);float d=dHand2(q,&m,&HA);float arm=cap(V(q.x,q.y,q.z*1.2f),V(0,-.5f,-.02f),V(0,-3.2f,-.05f),.245f,.37f);if(NEAR(arm))arm+=.008f*fbm(mul(q,8),3)+.004f*ns(mul(q,36));if(arm<d-.02f)m=SKIN;d=smin(d,arm,.14f);
 if(NEAR(d)&&q.z>0&&band_<.5f){float c=cres(q),M=cresM(q);
  d-=.038f*M*gs(c-.028f,.036f);                                             // swollen lip
  d+=.062f*(1-ss(-.055f,-.003f,c));                                       // the raw bed
  if(c<.0f)d+=.030f*fbm(mul(q,15),3)+.014f*ns(mul(q,42))-.012f*fabsf(sinf(q.x*26+q.y*9+3*ns(mul(q,5))));
  float fl=ns(V(q.x*13,q.y*13,7));d-=.040f*M*gs(c+.012f,.016f)*ss(-.1f,.5f,fl);              // skin lifting at the edge
  d+=.012f*M*sinf(c*85)*ss(.02f,.05f,c)*(1-ss(.10f,.20f,c));                                 // puckering
 }
 if(q.z>-.05f&&band_<.5f)for(int i=0;i<9;i++){float x=BL[i][0],y=BL[i][1],R=BL[i][2];float z=.215f*sqrtf(fmaxf(1-x*x/.105f,0.02f));d=smin(d,ell(q,V(x*.86f,y,z),V(R*1.25f,R*1.05f,R*.55f)),.045f);}
 if(band_>.5f){float body=d;float c=1e9;for(int b=0;b<6;b++){float y0=-.02f-.135f*b,sl=(b&1?.20f:-.14f);float ac=q.y-y0-sl*q.x;float e=fmaxf(fabsf(ac+.012f*sinf(q.x*9+b))-.085f,fabsf(body-.020f-.007f*(b%3)-.007f*sinf(ac*80+q.x*5)-.010f*ns(mul(q,8)))-.018f);c=smin(c,e,.02f);}
  float kn=ell(q,V(.05f,-.36f,.32f),V(.085f,.055f,.05f));kn=smin(kn,cap(q,V(.05f,-.36f,.33f),V(.22f,-.27f,.30f),.024f,.034f),.03f);kn=smin(kn,cap(q,V(.05f,-.36f,.33f),V(.19f,-.50f,.29f),.024f,.034f),.03f);if(NEAR(kn))kn+=.008f*ns(mul(q,22));c=smin(c,kn,.02f);PUT(c*.85f,CHINA);}
 *mm=m;return d;}
static v3 LD;static float map(v3 p,int*mm){int m=NONE;float d=1e9;int k;float t;
 switch(scene){
 case S_HEAD:{d=dHead(p,&m);if(only_>.5f)break;t=dBody(p,&k);PUT(t,k);
  if(crowd_>0)for(int i=0;i<4;i++){v3 c=V((float[]){-2.2f,2.15f,-1.25f,1.35f}[i],(float[]){-.35f,-.2f,.15f,.3f}[i],-4.2f+crowd_*.5f);float e=ell(p,c,V(.46f,.66f,.55f));e=smin(e,cap(p,V(c.x,c.y-.5f,c.z),V(c.x,c.y-1.1f,c.z),.25f,.3f),.1f);e=smin(e,ell(p,V(c.x,c.y-1.9f,c.z),V(1.0f,.8f,.5f)),.15f);v3 q=V(fabsf(p.x-c.x),p.y,p.z);e=smax(e,-sph(q,V(.17f,c.y+.06f,c.z+.55f),.12f),.08f);PUT(e,MASK);}
  if(arm_>0){v3 a=V(-1.8f,-1.86f,1.0f),b=V(.95f,-1.62f,1.25f);float e=cap(p,a,b,.37f,.24f);if(NEAR(e))e+=.02f*fbm(mul(p,6),3)+.006f*ns(mul(p,30));
   e=smin(e,box(rz(sub(p,V(1.35f,-1.56f,1.25f)),-.12f),V(0,0,0),V(.42f,.2f,.13f),.12f),.12f);for(int i=0;i<4;i++)e=smin(e,cap(p,V(1.6f,-1.42f-i*.1f,1.3f),V(2.3f,-1.40f-i*.12f,1.15f),.075f,.06f),.05f);PUT(e,SKIN);
   if(band_>0){float bn=cap(p,a,b,.39f,.27f);float al=dot(sub(p,a),norm(sub(b,a)));bn=fmaxf(bn+.012f*sinf(al*34+p.y*8)+.01f*ns(mul(p,8)),fabsf(al-2.05f)-.38f);PUT(bn,CHINA);}}
  }break;
 case S_ITEM:d=dItem(p,&m);if(close_<.5f){t=dBoard(p,&k);PUT(t,k);}else{float ic=p.z+.02f+.16f*fabsf(ns(mul(p,3.2f)))-.10f*fabsf(ns(mul(p,6.5f)));PUT(ic*.7f,ICE);}break;
 case S_HANDL:d=cut_>0?dHandCut(handSpaceL(p),&m):dHand(handSpaceL(p),&m);{v3 q=handSpaceL(p);float c=cap(V(q.x,q.y,q.z),V(0,-.60f,0),V(0,-3,0),.40f,.52f);if(NEAR(c))c+=.04f*fbm(mul(q,4),3);PUT(c,CHINA);}break;
 case S_HANDR:{v3 q=handSpaceR(p);d=dHand(q,&m);float c=cap(q,V(0,-.60f,0),V(0,-3,0),.40f,.52f);if(NEAR(c))c+=.04f*fbm(mul(q,4),3);PUT(c,CHINA);if(noknife_<.5f){t=dKnife(p,&k);PUT(t,k);}}break;
 case S_HANDS:{v3 q=V(-(p.x+.95f),p.y+1.45f,p.z);q=rz(q,-.14f);v3 r=V(p.x-.95f,p.y+1.45f,p.z);r=rz(r,-.10f);v3 s=p.x<0?q:r;s=rx(s,-.15f);d=cut_>0&&p.x<0?dHandCut(s,&m):dHand(s,&m);float c=cap(s,V(0,-.60f,0),V(0,-3,0),.40f,.52f);if(NEAR(c))c+=.04f*fbm(mul(s,4),3);PUT(c,CHINA);if(close_>.5f){float ic=p.z+.34f+.16f*fabsf(ns(mul(p,3.2f)))-.10f*fabsf(ns(mul(p,6.5f)));PUT(ic*.7f,ICE);}}break;
 case S_BURN:d=dBurn(p,&m);break;
 case S_PIECES:d=item_==9?dFinger(p,&m):dPieces(p,&m);break;
 case S_BOARD:d=dBoard(p,&m);break;
 case S_CORR:{float dr=fmaxf(0,0);(void)dr;v3 q=V(fabsf(p.x),p.y,p.z);float cz=p.z/2.6f;float fz=(cz-floorf(cz)-.5f)*2.6f;d=1.30f-q.x;float rec=fmaxf(fabsf(fz)-.52f,p.y-.78f);d=smax(d,-1e9f,.01f);d=fminf(1.30f-q.x+.0f,1e9);if(rec<.0f)d=1.42f-q.x;d=fminf(d,fmaxf(.0f,1)*1e9f);
  if(NEAR(d)||1){float g=0;if(rec<0){g=.03f*ss(.05f,.0f,fabsf(fabsf(fz)-.36f))*(p.y<.6f)+.03f*ss(.03f,0,fabsf(p.y+.35f))*(fabsf(fz)<.36f);}else g=-.05f*ss(.10f,.06f,rec)+(.012f*sinf(p.z*30)+.01f*fbm(mul(p,4),2))*(p.y>-.55f)-.05f*ss(.05f,.0f,fabsf(p.y+.58f));d+=g;}m=rec<0?WOOD:PAPER;
  PUT(p.y+1.55f+.02f*fbm(mul(p,3),2),q.x<.72f?CLOTH:PLANK);PUT(1.50f-p.y,TILE);PUT(cap(V(q.x,p.y,p.z),V(1.12f,1.30f,-90),V(1.12f,1.30f,9),.07f,.07f),IRON);
  PUT(sph(V(q.x,p.y,fz),V(1.36f,-.38f,.40f),.045f),METAL);v3 lp=lampAt(p);PUT(ell(p,add(lp,V(0,.12f,0)),V(.20f,.12f,.20f)),LAMP);
  if(figs_>0){for(int i=0;i<(int)figs_;i++){float zz=-4.6f-2.6f*i,xx=i==0?.10f:(i&1?-.78f:.80f);v3 f=sub(p,V(xx,-.05f,zz));if(i==0)f=ry(f,figs_>1.5f?0:3.14f);else f=ry(f,i&1?1.57f:-1.57f);PUT(fig(f,i*1.7f+1,&k),k);}}
  d*=.8f;}break;
 case S_DECK:{float w=p.x/.34f;float fr=fabsf(w-floorf(w)-.5f);d=p.y+1.55f+.03f*ss(.44f,.5f,fr)+.015f*fbm(V(p.x*8,p.y,p.z*.9f),3);d=p.z<-3.6f?fmaxf(d,-(p.z+3.6f)*.7f):d;m=PLANK;
  for(int i=0;i<4;i++)PUT(cap(p,V(-9,-.42f-.30f*i,-3.3f),V(9,-.42f-.30f*i,-3.3f),i?.022f:.055f,i?.022f:.055f),METAL);float px=(p.x/1.5f-floorf(p.x/1.5f)-.5f)*1.5f;PUT(cap(V(px,p.y,p.z),V(0,-1.6f,-3.3f),V(0,-.42f,-3.3f),.045f,.045f),METAL);
  {v3 b=sub(p,V(-2.0f,.62f,-2.2f));float hl=ell(b,V(0,0,0),V(.62f,.52f,1.9f));hl=fmaxf(hl,b.y-.20f);if(NEAR(hl))hl+=.02f*sinf(b.y*30)+.01f*fbm(mul(p,5),2);PUT(hl*.8f,CHINA);PUT(cap(p,V(-2.0f,.75f,-1.0f),V(-2.0f,3.4f,-1.0f),.03f,.03f),METAL);PUT(cap(p,V(-2.0f,.75f,-3.3f),V(-2.0f,3.4f,-3.3f),.03f,.03f),METAL);}
  {float s=p.y+3.3f+.16f*fbm(V(p.x*.7f,p.z*1.1f,1),3);if(p.z<-3.6f)PUT(s*.7f,GLASS);}
  for(int i=0;i<(int)figs_;i++){float xx=figs_<1.5f?.75f:-1.15f+.62f*i,zz=-2.75f-.10f*(i%2);v3 f=sub(p,V(xx,-.05f,zz));f=ry(f,figs_<1.5f?2.5f:3.14f);if(fabsf(f.x)<.9f)PUT(fig(f,i*2.3f+.5f,&k),k);}
  d*=.8f;}break;
 case S_WALL:{float w=w_;v3 q=p;q.z+=1.02f-.42f*w;float hd=faceBase(headp(V(q.x,q.y*1.0f,q.z)))-.05f;d=p.z+.016f*ns(V(p.x*2,p.y*9,1))*.5f;d=smin(d,hd,.34f);
  float my=q.y+.60f;if(NEAR(d)){d+=.10f*w*gs(my-.02f,.10f)*gs(q.x,.20f)*(p.z>.1f);d+=.05f*w*(gs(fabsf(q.x)-.30f,.09f)*gs(q.y-.05f,.05f));}
  if(w>.75f)for(int s=-1;s<=1;s+=2){v3 h=sub(p,V(s*1.20f,-1.30f,-.02f));h.x*=s;h=rz(h,-.20f);float e=ell(h,V(0,0,0),V(.30f,.34f,.12f));for(int i=0;i<4;i++){float x=-.24f+.16f*i;e=smin(e,cap(h,V(x,.26f,.02f),V(x*1.35f,.78f-.08f*fabsf(i-1.4f),.0f),.075f,.06f),.05f);}e=smin(e,cap(h,V(-.24f,-.05f,.02f),V(-.58f,.26f,0),.08f,.065f),.06f);d=smin(d,e,.16f);}
  if(NEAR(d)){float cr=fbm(V(p.x*2.5f,p.y*2.5f,2),3);d+=.02f*ss(.0f,.05f,.05f-fabsf(cr));}m=PAPER;d*=.8f;}break;
 case S_RADIO:{d=box(p,V(0,-.1f,-.6f),V(1.62f,1.15f,.6f),.16f);if(NEAR(d))d+=.01f*fbm(V(p.x*2,p.y*14,p.z),3);m=WOOD;float gr=hypotf(p.x+.72f,p.y-.10f)-.66f;if(p.z>-.1f&&gr<0){float e=p.z+.05f+.05f*sinf(p.y*26)*.5f;d=smax(d,-(fmaxf(gr,-(p.z+.06f))),.02f);PUT(fmaxf(e,gr),GRILLE);}
  float win=box(p,V(.78f,.42f,.02f),V(.62f,.30f,.05f),.05f);d=smax(d,-win,.02f);PUT(box(p,V(.78f,.42f,-.06f),V(.62f,.30f,.05f),.03f),FACEW);{float bx=fmaxf(fabsf(p.x-.78f)-.66f,fabsf(p.y-.42f)-.34f);PUT(fmaxf(fabsf(bx)-.035f,fabsf(p.z)-.07f),METAL);}
  for(int i=0;i<3;i++){v3 kn=sub(p,V(.36f+.42f*i,-.42f,.08f));float r=hypotf(kn.x,kn.y);float e=fmaxf(r-(i==1?.19f:.13f)+.012f*sinf(atan2f(kn.y,kn.x)*22),fabsf(kn.z)-.12f);PUT(e,METAL);}
  PUT(p.y+1.27f+.02f*fbm(mul(p,3),2),WOOD);PUT(p.z+1.6f+.03f*fbm(mul(p,2),3),TILE);for(int i=0;i<3;i++)PUT(cap(p,V(-1.3f+.4f*i,1.0f,-.8f),V(-1.7f+1.1f*i,3.2f,-1.3f),.03f,.03f),IRON);}break;
 case S_POOL:{float gx=1.86f,gy=2.55f;int cy=floorf(p.y/gy+.5f);float ox=(cy&1)*.93f;int cx=floorf((p.x-ox)/gx+.5f);v3 q=V(p.x-ox-cx*gx,p.y-cy*gy,p.z);float h1=hs(cx,cy,5),h2=hs(cx,cy,6);q=rz(q,(h1-.5f)*.9f);q=sub(q,V(0,.10f,-1.55f-.5f*h2));
  if(len(sub(q,V(0,-.1f,0)))<1.9f){d=dHead(q,&m);if(m==HAIR)m=HAIR;}else d=len(sub(q,V(0,-.1f,0)))-1.7f;float bt=p.z+2.6f;PUT(bt,TILE);{float e=p.y-2.05f;float ed=fmaxf(-e,p.z-.35f);PUT(ed,TILE);}d*=.8f;}break;
 case S_BALL:{d=p.y+1.55f;m=FLOORB;float gx=1.75f,gz=2.3f;if(p.z<-1.0f&&p.z>-22){int cz=floorf(p.z/gz);float oz=(cz+.5f)*gz,ox=(cz&1)*.85f;int cx=floorf((p.x-ox)/gx);float px=p.x-ox-(cx+.5f)*gx,pz=p.z-oz;if(!(abs(cx)<1&&cz>-3)){float a=hs(cx,cz,1)*6.28f;v3 f=ry(V(px,p.y+.05f,pz),a);v3 A=sub(f,V(0,0,-.30f)),B=ry(sub(f,V(0,0,.30f)),3.14f);A=V(A.x,A.y,A.z);float e=fig(A,cx*3+cz,&k);PUT(e,k);e=fig(B,cx*5+cz*2,&k);PUT(e,k);}d=fminf(d,fmaxf(.35f,0)+0*px+.0f+fminf(gx*.5f-fabsf(px),gz*.5f-fabsf(pz))+.12f);}
  v3 c=sub(p,V(0,2.25f,-4.2f));float R=hypotf(c.x,c.z);PUT(hypotf(R-.95f,c.y)-.035f,METAL);PUT(hypotf(R-.5f,c.y-.35f)-.03f,METAL);PUT(cap(c,V(0,.2f,0),V(0,3,0),.03f,.03f),METAL);float an=atan2f(c.z,c.x);float sg=6.2832f/12;float af=an-floorf(an/sg+.5f)*sg;v3 l=V(R*cosf(af),c.y,R*sinf(af));PUT(ell(l,V(.95f,.13f,0),V(.045f,.10f,.045f)),LAMP);PUT(ell(l,V(.95f,-.16f,0),V(.03f,.09f,.03f)),FACEW);d*=.8f;}break;
 case S_TABLE:{d=p.y+1.55f+.02f*fbm(mul(p,3),2);m=PLANK;v3 q=V(fabsf(p.x),p.y,p.z);float tb=box(p,V(0,-.72f,-5.6f),V(.72f,.05f,4.9f),.04f);PUT(tb,CHINA);if(NEAR(tb)){}PUT(fmaxf(box(p,V(0,-.98f,-5.6f),V(.74f,.28f,4.92f),.04f)+.03f*sinf(p.z*9+p.x*9),p.y+.70f),CHINA);
  float gz=1.35f;if(p.z<-.9f&&p.z>-10){int cz=floorf(p.z/gz);float pz=p.z-(cz+.5f)*gz;v3 f=V(q.x-1.12f,p.y-.02f,pz);f=ry(f,p.x>0?1.25f+.25f*sinf(cz*2.f):1.25f+.3f*sinf(cz*3.f));PUT(fig(V(f.x,f.y+.22f,f.z),cz*1.3f+(p.x>0?9:0),&k),k);d=fminf(d,gz*.5f-fabsf(pz)+.14f);float rr=hypotf(q.x-.42f,pz);PUT(fmaxf(rr-.24f,fabsf(p.y+.655f)-.012f),CHINA);PUT(ell(V(fabsf(p.x),p.y,pz),V(0,-.45f,0),V(.03f,.16f,.03f)),pz<9?PORC:PORC);PUT(ell(V(fabsf(p.x),p.y,pz),V(0,-.27f,0),V(.022f,.045f,.022f)),LAMP);}
  {v3 c=sub(p,V(0,-.70f,.35f));float ch=box(c,V(0,0,0),V(.36f,.045f,.32f),.03f);ch=fminf(ch,cap(V(fabsf(c.x),c.y,c.z),V(.31f,-.85f,.28f),V(.31f,.95f,.30f),.04f,.035f));ch=fminf(ch,cap(V(fabsf(c.x),c.y,c.z),V(.31f,-.85f,-.27f),V(.31f,0,-.27f),.035f,.035f));for(int i=0;i<3;i++)ch=fminf(ch,cap(c,V(-.31f,.40f+.24f*i,.30f),V(.31f,.40f+.24f*i,.30f),.032f,.032f));PUT(ch,WOOD);}
  {v3 f=sub(p,V(0,.10f,-10.9f));PUT(fig(f,2.2f,&k),k==MASK?PORC:ROBE);}d*=.8f;}break;
 case S_DISH:{float r=hypotf(p.x,p.y);float z=.02f+.16f*ss(1.05f,1.75f,r);d=fmaxf(fabsf(p.z-z)-.035f,r-1.75f)*.75f;m=CHINA;PUT(p.z+.05f+.01f*fbm(mul(p,3),2),IRON);
  if(item_!=4){float b=ell(p,V(-.14f,-.06f,.06f),V(.98f,.66f,.24f));if(NEAR(b))b+=.09f*fbm(mul(p,3.2f),4)+.02f*sinf(p.x*17+4*ns(mul(p,2)));PUT(b*.8f,MASH);}
  float pc=dPieces(p,&k);PUT(pc*.9f,k);
  if(kind_!=2)for(int i=0;i<26;i++){float x=hs(i,4,8)*1.5f-.80f,y=hs(i,5,8)*1.15f-.58f;if(fabsf(p.x-x)>.12f||fabsf(p.y-y)>.12f)continue;int kk;float z=.62f;for(int t=0;t<26;t++){float e=fminf(dPieces(V(x,y,z),&kk),z-.10f);if(e<.012f||z<.1f)break;z-=e*.7f;}v3 a=V(x,y,z+.012f);float an=hs(i,6,8)*6.28f;PUT(ell(rz(sub(p,a),an),V(0,0,0),V(.040f,.020f,.012f)),HERB);}
  if(kind_==1){float pool=fmaxf(p.z-.075f-.012f*ns(mul(p,4)),ell(V(p.x,p.y,0),V(.05f,-.1f,0),V(1.18f,.86f,1))+.13f*fbm(V(p.x*2.2f,p.y*2.2f,4),3));PUT(pool*.8f,SAUCE);for(int i=0;i<9;i++)PUT(sph(p,V(cosf(i*.7f+.3f)*(.86f+.16f*hs(i,1,6)),sinf(i*.7f+.3f)*(.62f+.14f*hs(i,2,6))-.06f,.12f),.045f+.02f*hs(i,3,6)),HERB);}
  if(kind_==0){for(int i=0;i<2;i++){v3 q=sub(p,V(-.92f+.30f*i,-.22f-.34f*i,.26f+.03f*i));q=rz(q,.3f-.7f*i);q=rx(q,-.62f);float l=fmaxf(hypotf(q.x,q.y)-.30f,fabsf(q.z)-.035f);float a=atan2f(q.y,q.x)*8/6.2832f;l+=.018f*gs(a-roundf(a),.07f)*(hypotf(q.x,q.y)<.25f);PUT(l*.8f,ZEST);}for(int i=0;i<16;i++){v3 a=V(hs(i,1,8)*1.6f-.85f,hs(i,2,8)*1.1f-.6f,.5f);if(fabsf(p.x-a.x)<.2f&&fabsf(p.y-a.y)<.2f){float g=1e9;int kk;float zz=.7f;(void)g;(void)kk;(void)zz;}PUT(cap(p,V(a.x*1.25f,a.y*1.25f,.10f),V(a.x*1.25f+.09f,a.y*1.25f+.05f*hs(i,3,8),.12f),.014f,.010f),ZEST);}}
  if(kind_==2){v3 a=V(-.98f,-.42f,.20f),b=V(.62f,.60f,.62f);PUT(cap(p,a,b,.022f,.012f),DARK);v3 dr=norm(sub(b,a));for(int i=0;i<30;i++){float t=.06f+i*.031f;v3 c=add(a,mul(sub(b,a),t));float sg=i&1?1:-1;v3 e=add(c,add(mul(dr,.13f),mul(V(-dr.y,dr.x,.25f),sg*.13f)));PUT(cap(p,c,e,.016f,.006f),HERB);}for(int i=0;i<40;i++){float x=hs(i,1,9)*2.4f-1.2f,y=hs(i,2,9)*2.0f-1.0f;PUT(sph(p,V(x,y,.07f+.02f*(hypotf(x,y)>1)),.012f+.018f*hs(i,3,9)),DARK);}}
  if(kind_==3){for(int i=0;i<4;i++){v3 a=V(-1.02f+.05f*i,-.10f+.05f*i,.12f);for(int g=0;g<6;g++){float q=(g+1)/6.f;v3 b=V(-1.02f+q*(.62f+.18f*i),-.10f-.52f*sinf(q*2.2f+.25f*i)+.10f*i,.14f+.09f*fabsf(sinf(q*8+i*2)));PUT(cap(V(p.x,p.y,p.z),a,b,.050f,.042f),VEG);a=b;}}for(int i=0;i<22;i++){float an=hs(i,1,2)*6.28f,rr=.10f+.22f*hs(i,2,2);PUT(sph(p,V(-.72f+rr*cosf(an),.52f+rr*sinf(an)*.8f,.11f+.05f*hs(i,4,2)),.055f),ROE);}}
  }break;
 case S_PAN:{float r=hypotf(p.x,p.y);d=fmaxf(r-1.42f,fabsf(p.z+.1f)-.06f);d=smin(d,hypotf(r-1.42f,p.z-.1f)-.09f,.12f);if(NEAR(d))d+=.012f*fbm(mul(p,6),3);m=IRON;PUT(cap(p,V(0,-1.45f,.1f),V(0,-3.6f,.35f),.15f,.2f),IRON);PUT(p.z+.7f+.02f*fbm(mul(p,3),3),INKY);for(int i=0;i<4;i++){float a=i*1.571f+.785f;PUT(cap(p,V(cosf(a)*1.2f,sinf(a)*1.2f,-.32f),V(cosf(a)*2.4f,sinf(a)*2.4f,-.32f),.06f,.06f),IRON);}}break;
 case S_PLATE:{float r=hypotf(p.x,p.y);float z=.02f+.16f*ss(1.05f,1.75f,r);d=fmaxf(fabsf(p.z-z)-.035f,r-1.75f+.05f*ss(.75f,.95f,ns(V(atan2f(p.y,p.x)*4,1,1))));d*=.75f;m=CHINA;PUT(p.z+.05f+.01f*fbm(mul(p,3),2),IRON);}break;
 case S_GARN:{if(kind_==0){v3 q=rx(sub(p,V(.75f,.62f,.24f)),.5f);d=fmaxf(len(V(q.x,q.y,0))-.34f,fabsf(q.z)-.05f);float a=atan2f(q.y,q.x)*8/6.2832f;d+=.02f*gs(a-roundf(a),.08f)-.0f;d=d*.8f;m=RIND;}
   else if(kind_==1){float f=.05f+.03f*ns(mul(p,3));d=fmaxf(ell(p,V(0,-.15f,.0f),V(1.05f,.72f,.09f))+.09f*fbm(V(p.x*2,p.y*2,0),3),-1);m=MEAT;(void)f;}
   else {d=1e9;for(int i=0;i<4;i++){v3 a=V(-.95f+.1f*i,.35f,.1f);for(int s=0;s<5;s++){float q=(s+1)/5.f;v3 b=V(-.95f+.1f*i+q*(.55f+.3f*i),.35f+.42f*sinf(q*3+i)+.1f*i,.14f+.08f*sinf(q*9+i*2));d=smin(d,cap(p,a,b,.06f,.05f),.03f);a=b;}}for(int i=0;i<10;i++)d=smin(d,sph(p,V(hs(i,1,3)*2-1,-.55f-.25f*hs(i,2,3),.05f),.04f+.05f*hs(i,3,3)),.02f);m=VEG;}}break;
 case S_NINE:{v3 q=p;float a=.12f*sinf(p.y*2);q.x+=a*.3f;
  float o=cap(q,V(0,.35f,-.25f),V(0,-3.4f,-.5f),1.08f,2.1f);float y=cl(-p.y,0,3);o+=.07f*sinf(atan2f(q.x,q.z+.4f)*11+2*ns(mul(p,1.3f)))*(.3f+.4f*y)+.06f*fbm(mul(p,2.4f),4);
  float in=ell(q,V(0,.18f,.62f),V(.66f,.98f,1.0f));o=smax(o,-in,.08f);d=o*.75f;m=ROBE;
  float mk=ell(p,V(.02f,.10f,.10f),V(.52f,.78f,.42f));mk=smax(mk,-ell(V(fabsf(p.x-.02f),p.y,p.z),V(.21f,.17f,.55f),V(.13f,.07f,.09f)),.10f);if(NEAR(mk)){float c=fabsf(ns(V(p.x*3.1f+4,p.y*2.3f,1))+.35f*ns(mul(p,8)));mk+=.03f*(1-ss(0,.03f,c))+.006f*fbm(mul(p,14),2);}PUT(mk,MASK);}break;
 case S_GALLEY:{d=p.z+1.2f;float fx=fabsf(p.x/.62f-floorf(p.x/.62f)-.5f),fy=fabsf(p.y/.62f-floorf(p.y/.62f)-.5f);d+=.05f*ss(.44f,.5f,fmaxf(fx,fy))+.02f*fbm(mul(p,2),3)+.10f*(hs(floorf(p.x/.62f),floorf(p.y/.62f),9)>.93f);m=TILE;
  float r=hypotf(p.x,p.y-.75f);PUT(fmaxf(r-1.02f,p.z+1.35f)*1.f>0?1e9:1e9,GLASS);float ho=r-1.02f;d=smax(d,-fmaxf(ho,-p.z-1.8f),.03f);
  PUT(fmaxf(p.z+1.42f,ho),GLASS);
  float ri=hypotf(r-1.12f,(p.z+1.1f)*.9f)-.17f;if(NEAR(ri))ri+=.02f*fbm(mul(p,7),3);PUT(ri,METAL);for(int i=0;i<8;i++){float a=i*.785f+.2f;PUT(sph(p,V(cosf(a)*1.14f,.75f+sinf(a)*1.14f,-.92f),.065f),METAL);}
  float pi=cap(p,V(-1.75f,3,-.95f),V(-1.75f,-3,-.95f),.13f,.13f);if(NEAR(pi))pi+=.02f*fbm(mul(p,5),3);PUT(pi,IRON);PUT(cap(p,V(-1.75f,-.55f,-.95f),V(-1.75f,-.45f,-.95f),.2f,.2f),IRON);
  float ct=box(p,V(0,-2.35f,.4f),V(6,.9f,1.4f),.04f);if(NEAR(ct))ct+=.014f*fbm(mul(p,3),3);PUT(ct,METAL);
  v3 h=sub(p,V(1.72f,-.05f,-.9f));PUT(cap(h,V(0,.75f,0),V(.04f,.1f,.04f),.02f,.02f),METAL);float cl_=fmaxf(fabsf(h.x-.02f)-.15f+.1f*h.y,fabsf(h.y+.22f)-.36f);PUT(fmaxf(cl_,fabsf(h.z)-.02f),METAL);
  }break;
 case S_CLOCHE:{float r=hypotf(p.x,p.z);d=ell(p,V(0,-.9f,0),V(1.55f,1.75f,1.55f));d=fmaxf(d,-p.y-.9f);if(NEAR(d))d+=.02f*fbm(mul(p,3),3)+.05f*gs(hypotf(p.x-.5f,p.y+.1f),.22f);m=METAL;PUT(sph(p,V(0,1.0f,0),.17f),METAL);PUT(hypotf(r-1.6f,p.y+.92f)-.09f,METAL);float pl=fmaxf(fabsf(p.y+1.05f)-.04f,r-2.05f);PUT(pl,CHINA);PUT(p.y+1.14f+.05f*sinf(p.x*3)*ss(.4f,2,p.z),CLOTH);
  for(int i=0;i<4;i++){if(cut_>0&&i==2)continue;v3 a=V(-.45f+.22f*i,-.86f,1.52f);float e=cap(p,a,V(a.x+.02f,-.97f,1.78f),.075f,.07f);e=smin(e,cap(p,V(a.x+.02f,-.97f,1.78f),V(a.x+.03f,-1.2f,1.9f),.07f,.06f),.04f);if(NEAR(e))e+=.01f*ns(mul(p,20));PUT(e,SKIN);PUT(ell(p,V(a.x+.03f,-1.14f,1.965f),V(.045f,.07f,.025f)),BONE);}}break;
 case S_BOAT:{d=p.y+1.0f+.12f*fbm(V(p.x*1.2f,p.z*2.5f,1),4)+.05f*sinf(p.z*3+p.x);d*=.7f;m=GLASS;v3 b=V(p.x,p.y+.72f,p.z);float w=.34f*sqrtf(fmaxf(1-b.x*b.x/1.35f,0.001f));float hl=fmaxf(fabsf(b.z)-w*(1+.6f*b.y),fmaxf(fabsf(b.y)-.2f-.12f*b.x*b.x,fabsf(b.x)-1.15f));hl=fmaxf(hl,-fmaxf(fabsf(b.z)-w*(1+.6f*b.y)+.06f,-b.y-.05f));PUT(hl*.7f,WOOD);
  for(int s=0;s<2;s++){float cx=s?.42f:-.4f;float e=ell(p,V(cx+(s?-.05f:.05f),-.42f,0),V(.2f,.32f,.18f));e=smin(e,sph(p,V(cx+(s?-.10f:.12f),-.02f,.04f),.125f),.07f);PUT(e+.02f*fbm(mul(p,6),2),s?INKY:CLOTH);}
  PUT(cap(p,V(-.2f,-.45f,.2f),V(-.75f,-1.0f,1.0f),.025f,.03f),WOOD);}break;
 case S_TITLE:{ /* a drowned face looking up, the ship far above it */
  v3 q=p;q=mul(sub(q,V(0,-1.80f,-.6f)),1/1.32f);q.y+=.1f;d=dHead(q,&m)*1.32f;if(m==HAIR)m=HAIR;}break;
 }
 *mm=m;return d;}

/* ---- surface: albedo, red, yellow, gloss ---- */
typedef struct{float a,r,y,g,R,G,B;}mt;
static void rgb(mt*s,float R,float G,float B){s->R=R;s->G=G;s->B=B;}
static void rmix(mt*s,float R,float G,float B,float t){t=cl(t,0,1);s->R=mix(s->R,R,t);s->G=mix(s->G,G,t);s->B=mix(s->B,B,t);}
static float anchor(float x,float y){float d=fmaxf(fabsf(x)-.022f,fabsf(y)-.17f);d=fminf(d,fabsf(hypotf(x,y-.215f)-.05f)-.018f);d=fminf(d,fmaxf(fabsf(x)-.11f,fabsf(y-.10f)-.02f));float r=fabsf(hypotf(x,y-.02f)-.19f)-.024f;d=fminf(d,fmaxf(r,y+.05f));d=fminf(d,hypotf(fabsf(x)-.18f,y+.03f)-.035f);return d;}
static mt portion(v3 p,int m,v3 n,float N){mt s={.8f,.2f,0,.7f};int k=item_;
 float A[9]={.98f,.92f,1.0f,.80f,.66f,.62f,.80f,.95f,.8f},R[9]={0,.26f,.05f,.42f,.80f,.80f,.20f,.24f,0};s.a=A[k]+.3f*N;s.r=R[k]+.22f*N*(R[k]>.1f);if(k==0)s.y=.14f;if(m==SCALE){s.a=.30f+.2f*N;s.r=.05f;}if(m==SKIN&&k==5){s.a=.92f+.2f*N;s.r=.14f;}
 if(k==5&&m==MEAT){float f=ss(.25f,.5f,ns(V(p.x*5,p.y*9,p.z*6)));s.a=mix(s.a,1.0f,.7f*f);s.r=mix(s.r,.25f,.7f*f);}
 if(k==6&&m==MEAT)s.r=1;
 if(st_>.5f&&st_<1.5f){float g=ns(mul(p,30)),h=ns(mul(p,13));if(k==2||k==5||k==6){s.r=fminf(1,s.r+.18f+.3f*ss(.1f,.5f,h));}else{float c=ss(.05f,.30f,g+.5f*h)*ss(-.1f,.4f,n.z);s.a=mix(s.a,1.14f,c);s.r*=1-c;s.y*=1-c;s.g*=1-c;}}
 if(st_>1.5f){int i=0;float bd=1e9;for(int z=0;z<3;z++){float l=len(pieceQ(p,z));if(l<bd){bd=l;i=z;}}v3 q=pieceQ(p,i);
  float nn=fbm(mul(add(q,V(i*3,k,0)),5.0f),4),fine=fbm(mul(q,17),3),top=ss(.05f,.60f,n.z);
  static const float GO[9][3]={{246,186,84},{238,164,74},{244,200,128},{232,158,78},{240,150,58},{196,104,44},{226,140,58},{250,204,110},{200,140,70}};
  static const float FL[9][3]={{255,236,180},{255,238,212},{255,246,230},{255,232,214},{246,170,90},{232,122,100},{244,190,150},{255,244,222},{240,210,160}};
  s.a=1.12f;s.g=1.0f;s.r=s.y=0;rgb(&s,FL[k][0],FL[k][1],FL[k][2]);
  float cr=top;if(k==5){float rim=ss(.60f,.92f,fmaxf(fabsf(q.x)/.235f,fabsf(q.y)/.42f)+.10f*nn);cr=fmaxf(rim,1-top);if(rim<.5f)rmix(&s,250,196,176,.8f*ss(.18f,.42f,ns(V(q.x*7,q.y*12,q.z*8))));}
  if(k==4&&m==MEAT)cr=.35f+.5f*top;
  rmix(&s,GO[k][0],GO[k][1],GO[k][2],cr);
  rmix(&s,174,92,30,cr*ss(-.05f,.45f,nn+.35f*fine)*.85f);                                  // deeper gold
  float gr=(k==1||k==3||k==2||k==7||k==6)?ss(.80f,.97f,sinf((q.x*.75f+q.y*.66f)*21+.8f*ns(mul(q,3)))):0;
  rmix(&s,84,38,14,cr*cl(ss(.22f,.62f,nn+.3f*fine)*.75f+gr*.85f,0,1)*(k==5?.95f:.8f));       // crisp edges and bar marks
  if(k==0){float e=ss(.78f,1.0f,hypotf(q.x,q.y*.86f)/.29f);rmix(&s,150,80,28,e*.8f);}
  if(m==SCALE)rmix(&s,120,66,34,.75f);
  s.a*=1-.12f*ss(.2f,.6f,-nn);s.R=cl(s.R,1,255);return s;}
 s.a=cl(s.a,.01f,1.15f);s.r=cl(s.r,0,1);return s;}
static mt surf(v3 p,int m,v3 n){mt s={.7f,0,0,.15f};float N=fbm(mul(p,3.1f),4);
 if((scene==S_PIECES||scene==S_DISH)&&item_!=9&&item_!=8&&(m==MEAT||m==SKIN||m==RIND||m==SCALE))return portion(p,m,n,N);
 switch(m){
 case PORC:s.a=scene==S_HEAD?1.02f+.12f*N:1.0f;s.g=.6f;if(scene==S_HEAD){v3 q=headp(p);if(mask_<1.5f){float ax=fabsf(q.x);s.r=.55f*gs(ax-.36f,.12f)*gs(q.y+.30f,.12f);float my=q.y+.56f-.35f*q.x*q.x;s.a*=1-.75f*gs(my,.022f)*(ax<.26f);s.r+=.8f*gs(my,.05f)*(ax<.2f);s.a*=1-.8f*gs(q.y-.27f-.25f*ax+.5f*ax*ax,.022f)*(ax>.12f&&ax<.5f);}else{s.a=.78f+.3f*N;s.r=.12f;}}return s;
 case TAPE:{v3 q=headp(p);s.a=.98f+.1f*N;s.y=.32f;s.g=.05f;float w=q.y*7.5f+1.3f*q.x+.9f*sinf(q.x*2.2f+seed_);float fr=w-floorf(w);float u=(atan2f(q.x,q.z)*1.0f+floorf(w)*.13f)*22;float tk=fabsf(u-floorf(u)-.5f);int big=((int)floorf(u)%5+5)%5==0;s.a*=1-.85f*ss(.42f,.47f,tk)*(fr<(big?.55f:.28f));s.a*=1-.6f*ss(.90f,.97f,fr);return s;}
 case PLATEM:{v3 q=headp(p);v3 f=rz(sub(q,V(.03f,-.10f,1.12f)),.12f);s.a=1.05f+.08f*N;s.g=.02f;float R=hypotf(f.x,f.y);s.a*=1-.35f*gs(R-.62f,.02f);float ml=fabsf(hypotf(f.x*.92f,f.y-.12f)-.52f)-.022f+.02f*ns(mul(q,12));if(f.y<-.12f){s.a*=1-.85f*(1-ss(-.004f,.016f,ml));s.r=.9f*(1-ss(-.004f,.03f,ml));}return s;}
 case PAPER:{float x=scene==S_CORR?p.z:p.x,y=p.y;float u=x*1.9f,v=y*1.55f;int iu=floorf(u);v+=(iu&1)*.5f;float fu=u-iu-.5f,fv=v-floorf(v)-.5f;float l=hypotf(fu*1.5f,fv);float pt=ss(.05f,.0f,fabsf(l-.30f)-.02f)+ss(.10f,.05f,l)+ss(.04f,.0f,fabsf(fu)-.01f)*(fabsf(fv)>.33f);s.a=.52f+.28f*N-.24f*cl(pt,0,1);s.g=.08f;s.r=.10f+.35f*ss(.1f,.5f,fbm(V(x*.8f,y*2.2f,4),3));if(scene==S_CORR&&y<-.58f){s.a=.26f+.15f*N;s.r=.12f;}return s;}
 case LAMP:s.a=3.f;s.y=.25f;return s;
 case PLANK:s.a=.34f+.26f*fbm(V(p.x*9,1,p.z*1.1f),3);s.g=.35f;s.r=.06f;return s;
 case FLOORB:{int c=(int)floorf(p.x/.9f)+(int)floorf(p.z/.9f);s.a=(c&1)?.75f+.2f*N:.10f;s.g=.8f;return s;}
 case GRILLE:s.a=.42f+.2f*N;s.g=.05f;s.y=.1f;return s;
 case FACEW:s.a=1.5f;s.y=.35f;s.g=.8f;if(scene==S_RADIO){float u=(p.x-.20f)*11;float tk=fabsf(u-floorf(u)-.5f);s.a*=1-.8f*ss(.40f,.46f,tk)*(p.y>.42f&&p.y<((int)floorf(u)%4==0?.62f:.54f));s.a*=1-.8f*ss(.01f,.0f,fabsf(p.y-.41f)-.006f);}return s;
 case MASH:s.a=1.14f+.05f*N;s.g=.55f;rgb(&s,255,240,204);rmix(&s,246,204,120,ss(.1f,.5f,fbm(mul(p,2.1f),3))*.7f);if(ns(mul(p,30))>.62f)rmix(&s,60,50,40,.8f);return s;
 case ZEST:{s.a=1.2f;s.g=.9f;rgb(&s,255,220,66);for(int i=0;i<2;i++){v3 q=sub(p,V(-.92f+.30f*i,-.22f-.34f*i,.26f+.03f*i));q=rz(q,.3f-.7f*i);q=rx(q,-.62f);float R=hypotf(q.x,q.y);if(R<.31f&&fabsf(q.z)<.06f){float a=atan2f(q.y,q.x)*8/6.2832f;rmix(&s,255,250,214,fmaxf(gs(R-.255f,.018f),gs(a-roundf(a),.075f)*(R<.25f)));}}return s;}
 case HERB:s.a=.95f+.2f*N;s.g=.5f;rgb(&s,96,138,52);rmix(&s,48,82,34,ss(-.1f,.5f,N));return s;
 case ROE:s.a=1.15f;s.g=1;rgb(&s,250,128,36);rmix(&s,255,190,90,ss(-.2f,.4f,ns(mul(p,9))));return s;
 case SAUCE:s.a=.95f;s.g=1;rgb(&s,214,138,38);rmix(&s,132,70,16,ss(-.1f,.45f,fbm(mul(p,2.6f),4)));if(ns(mul(p,15))>.42f)rmix(&s,255,226,150,.8f);return s;
 case VEG:if(scene==S_DISH){s.a=1.05f;s.g=.9f;rgb(&s,92,142,58);rmix(&s,40,84,40,ss(-.1f,.4f,N));return s;}break;
 default:break;}
 switch(m){
 case SKIN:s.a=.70f+.32f*N;s.g=.22f;s.r=.10f+.12f*N;
  if(scene==S_HEAD||scene==S_TITLE){v3 q=headp(scene==S_TITLE?add(mul(sub(p,V(0,-1.80f,-.6f)),1/1.32f),V(0,.1f,0)):p);float ax=fabsf(q.x),my=mouthY(q.x);if(p.z>.95f&&arm_>0&&p.y<-1.3f){v3 a=V(-1.8f,-1.86f,1.0f),b=V(.95f,-1.62f,1.25f);float al=dot(sub(p,a),norm(sub(b,a)));if(tat_>0){v3 dr=norm(sub(b,a));float t=anchor((al-1.55f)*.74f,(p.y-(a.y+dr.y*al)-.03f)*.74f);float ed=.012f*ns(mul(p,26));s.a*=1-.86f*(1-ss(-.004f,.02f,t+ed));}break;}
   if(q.z>.2f&&q.y>-1.1f){for(int k=-1;k<=1;k+=2){float e=eyeOpenD(q,k);s.r+=.75f*gs(e-.01f,.035f)*(q.z>.4f);s.a*=1-.35f*gs(e-.02f,.09f);}
    float o=mo_*(1-cl(ax*ax/(mw_*mw_),0,1));float mm=fmaxf(fabsf(q.y-my)-o-.02f,(ax-mw_)*.6f);s.r+=(teeth_>0?.62f:.26f)*(1-ss(0,.05f,mm));if(hair_==2){float l=1-ss(.01f,.05f,mm);s.a*=1-.55f*l;s.r+=.6f*l;}s.r+=.12f*gs(q.y+.24f,.1f)*gs(ax,.12f);
    float bw=gs(q.y-.285f-.05f*sinf(ax*4),.04f)*gs(ax-sp_-.02f,.17f);if(hair_!=0||beard_||must_)s.a*=1-(age_>.7f?.15f:.62f)*bw*(.6f+.6f*ns(V(q.x*46,q.y*18,1)));}
   if(gill_>0&&q.y<-.95f)for(int i=0;i<4;i++){float gx=ax-.26f,gy=q.y+1.12f+i*.14f-.25f*gx+.5f*gx*gx;s.r+=.9f*gs(gy,.035f)*(fabsf(gx)<.19f);}
   if(tat_>0&&arm_<.5f&&q.y<-1.0f){float an=atan2f(q.x,q.z+.33f);float t=anchor((an+tat_-1.0f+.02f)*.33f*.92f,(q.y+1.54f)*.92f);float ed=.012f*ns(mul(q,26));s.a*=1-.90f*(1-ss(-.004f,.022f,t+ed));s.r*=ss(-.01f,.03f,t);}
   if(hair_==4){float f=ns(mul(q,24));s.a*=1-.45f*ss(.45f,.7f,f)*(q.y<.1f&&q.y>-.4f);}
   s.a*=1-.10f*w_;}
  if(scene==S_HEAD&&hollow_>.5f){v3 q=headp(p);float e=ell(q,V(0,-.10f,.80f),V(.50f,.78f,.95f));if(e<.02f){s.a=.03f;s.r=0;s.g=0;}else s.r=fmaxf(s.r,.9f*(1-ss(.02f,.09f,e)));return s;}
  if(scene==S_HEAD&&blank_>.5f){s.r=.10f+.1f*N;s.a=.86f+.2f*N;return s;}
  if(scene==S_HEAD&&frost_>.5f){float f=ss(-.15f,.35f,fbm(mul(p,4.5f),4)+.25f*n.y);s.a=mix(s.a*.8f,1.15f,f);s.r*=1-.8f*f;}
  if(scene==S_BURN){v3 q=burnSp(p);s.a=.80f+.22f*N;s.r=.10f;if(q.z>0&&band_<.5f){float c=cres(q),M=cresM(q);float in=1-ss(-.012f,.008f,c);
    s.r=fmaxf(s.r,.62f*(.25f+.75f*M)*(1-ss(.0f,.15f,c)));s.a*=1-.22f*M*(1-ss(.0f,.20f,c));
    float ch=M*gs(c-.004f,.013f)*ss(-.35f,.25f,ns(V(q.x*10,q.y*10,5)));                      // charred rim
    float wet=.46f+.42f*fbm(mul(q,11),3);float fat=ss(.30f,.55f,ns(mul(q,19)));s.a=mix(s.a,wet,in);s.r=mix(s.r,1,in);s.g=mix(s.g,1,in);s.a=mix(s.a,.95f,in*fat*.7f);s.r=mix(s.r,.45f,in*fat*.7f);s.y=.22f*in*fat;
    s.a*=1-.88f*ch;for(int i=0;i<9;i++){float t=hypotf(q.x-BL[i][0]*.86f,q.y-BL[i][1])/BL[i][2];float k=1-ss(.75f,1.1f,t);s.a=mix(s.a,1.0f,k*.8f);s.r=mix(s.r,.42f,k);s.y=fmaxf(s.y,.05f*k);s.g=mix(s.g,1,k);}}}
  else if(scene==S_ITEM&&item_==5){s.a=.72f+.25f*N;s.r=.20f;if(clean_>.5f){s.a=.92f+.15f*N;s.r=.24f+.5f*ss(.2f,.6f,fbm(V(p.x*2,p.y*7,2),3));}else s.a*=1-.5f*ss(.5f,.7f,ns(mul(p,12)));if(watch_>0){float b=1-ss(.13f,.17f,fabsf(p.x-.72f-.1f*p.y+.02f*ns(mul(p,9))));s.a=mix(s.a*.50f,1.1f,b);s.r=mix(s.r+.12f,.02f,b);}else{float t=anchor((p.x-.62f)*.50f,(p.y-.02f)*.50f);s.a*=1-(clean_>.5f?.70f:.85f)*(1-ss(-.004f,.02f,t+.02f*ns(mul(p,22))));}}
  else if(scene==S_HANDL||scene==S_HANDR||scene==S_HANDS||(scene==S_PIECES&&item_==9)){s.a-=.10f*mut_*.6f;v3 q=scene==S_HANDL?handSpaceL(p):handSpaceR(p);if(mut_>=2){s.r+=.5f*ss(.3f,.7f,ns(mul(q,13)));s.g=.6f;}if(mut_>=4&&scene!=S_HANDS&&scene!=S_PIECES)for(int i=0;i<3;i++)s.r+=.9f*gs(q.y+.22f+i*.15f-.6f*q.x*q.x,.035f)*(fabsf(q.x)<.2f);}
  else if(item_==6){s.a=.66f+.3f*N;s.g=.5f;if(clean_>.5f){s.a=.90f+.18f*N;for(int i=0;i<FV.nn;i++)s.r=fmaxf(s.r,1.1f*(1-ss(.05f,.13f,len(sub(p,FV.nail[i])))));seg q=FV.s[8];s.r=fmaxf(s.r,.7f*(1-ss(.10f,.17f,len(sub(p,add(mul(add(q.a,q.b),.5f),V(0,0,.1f)))))));}}break;
 case EYE:{s.a=.95f;s.g=1;if(scene==S_HEAD||scene==S_TITLE){v3 q=headp(scene==S_TITLE?add(mul(sub(p,V(0,-1.80f,-.6f)),1/1.32f),V(0,.1f,0)):p);float sx=q.x<0?-1:1;v3 e=sub(q,V(sx*sp_,.050f,.545f));e.x-=lookx_*.1f*(1)+(asym_*.012f*sx);e.y-=look_*.1f;float r=hypotf(e.x,e.y);float ir=iris_;if(slitp_>1.5f){s.a=.02f;s.r=0;break;}if(slitp_>0){s.a=mix(.62f,.92f,ss(.05f,.075f,r));s.a=mix(.01f,s.a,ss(.012f,.019f,r));}else{s.a=mix(.30f+.2f*ns(V(atan2f(e.y,e.x)*9,1,1)),.95f,ss(ir-.012f,ir+.006f,r));s.a=mix(.02f,s.a,ss(ir*.42f,ir*.55f,r));}
   s.r=.35f*ss(.07f,.17f,r)+.6f*(1-ss(0,.1f,fabsf(ns(V(e.x*18,e.y*24,2)))))*ss(.08f,.15f,r);}
  else{v3 e;if(scene==S_PIECES||scene==S_DISH){e=pieceQ(p,1);e.y-=.05f;}else e=item_==2?sub(p,V(-.66f,.14f,0)):sub(p,V(-1.14f,.12f,0));float r=hypotf(e.x,e.y);if(item_==1){s.a=mix(.02f,.55f,ss(.075f,.085f,r));}else if(item_==2){s.a=.86f;e=sub(p,V(-.64f,.09f,.43f));s.r=.55f*(1-ss(0,.13f,fabsf(ns(V(e.x*17,e.y*21,2)))))+.25f*ss(.10f,.17f,hypotf(e.x,e.y));}else{s.a=mix(.4f+.3f*ns(V(atan2f(e.y,e.x)*9,1,1)),.95f,ss(.062f,.072f,r));s.a=mix(.02f,s.a,ss(.026f,.034f,r));s.r=.5f*(1-ss(0,.12f,fabsf(ns(V(e.x*18,e.y*24,2)))))*ss(.07f,.14f,r);}}}break;
 case CLOTH:s.a=cloth_*(.9f+.4f*N);s.g=.02f;if(stripe_>0)s.a*=sinf(p.y*17+p.x*p.x*2)>0?1:.25f;break;
 case HAIR:s.a=hair_==2||hair_==3||hair_==6?.10f:hair_==4?.24f:hair_==1||beard_?.60f:.12f;if(must_>0)s.a=.14f;s.a*=1+.6f*N;s.g=hair_==2||hair_==3?.5f:.12f;if(hair_==4)s.r=.45f;break;
 case METAL:s.a=scene==S_HANDR||mask_>2.5f?.98f+.2f*N:.34f+.2f*N;s.g=.95f;s.r=(scene==S_HANDR?.8f:.35f)*ss(.12f,.4f,N);if(scene==S_HANDR)s.a*=1-.4f*s.r;break;
 case WOOD:s.a=.30f+.22f*fbm(V(p.x*1.4f,p.y*16,p.z*3),3);{float st=ss(.0f,.35f,fbm(V(p.x*1.3f+3,p.y*1.3f,1),3));s.a*=1-.6f*st;s.r=.35f*st+.1f;}s.g=.12f;break;
 case MEAT:s.a=.55f+.35f*N;s.r=.75f;s.g=.8f;if(item_==2&&scene==S_ITEM){if(clean_>.5f){s.a=1.02f+.16f*N;s.r=.03f;s.g=.9f;}else{s.a=.60f+.3f*N;s.r=.36f;s.a*=1-.6f*ss(.35f,.65f,ns(mul(p,14)));}}if(scene==S_PIECES&&item_==9){s.a=.32f;s.r=1;}else if(scene==S_PIECES){s.a+=.15f*sinf(p.y*30);s.r=item_==1||item_==2?.3f:item_==3?.4f:.7f;}if(scene==S_GARN){s.a=.3f;s.r=.25f;s.g=1;}break;
 case BONE:s.a=.86f+.2f*N-.35f*ss(.1f,.5f,ns(mul(p,8)));s.g=.6f;if(scene==S_HANDL||scene==S_HANDR||scene==S_HANDS||scene==S_BURN||(scene==S_PIECES&&item_==9))s.a=mut_>=3?.18f:.72f+.2f*N;break;
 case ROBE:s.a=.62f+.3f*N;s.y=1;s.g=.04f;break;
 case GOLD:s.a=.95f;s.y=1;s.g=1;break;
 case MASK:s.a=scene==S_HEAD?.16f:.98f;s.g=.05f;break;
 case SHELL:s.a=.16f+.1f*N;s.g=.7f;{v3 q=p;(void)q;if(n.z>.2f&&p.z<.33f)s.a+=.25f*(p.z<.18f);}break;
 case SCALE:s.a=.55f+.35f*N;s.g=.75f;s.r=.10f;if(clean_>.5f){float bl=p.y+.40f-.16f*p.x*p.x+.02f*ns(V(p.x*6,1,1));s.a=.86f+.2f*N;s.r=.16f+.55f*ss(.1f,.5f,fbm(mul(p,2.3f),3));s.r=fmaxf(s.r,1.0f*gs(bl,.055f)*ss(-.80f,-.66f,p.x)*(1-ss(.45f,.6f,p.x)));s.g=.6f;}if(item_==7){if(clean_<.5f){s.r=.2f;s.a=.72f+.3f*N;}if(scar_>0){float x=p.x-.02f,y=p.y-.05f;float a=fmaxf(hypotf(x,y)-.30f,-(hypotf(x+.16f,y)-.29f));float t=1-ss(-.01f,.025f,a+.02f*ns(mul(p,18)));s.r=mix(s.r,1,t);s.a=mix(s.a,.8f,t);}}{float g=p.x+.86f-.34f*p.y*p.y;s.r+=.8f*gs(g,.05f)*(fabsf(p.y)<.5f);}break;
 case CHINA:s.a=.86f+.25f*N;s.g=scene==S_PLATE||scene==S_CLOCHE||scene==S_DISH?.6f:.02f;if(scene==S_PLATE||scene==S_DISH){float r=hypotf(p.x,p.y);s.a*=1-.6f*gs(r-1.52f,.022f);float c=fabsf(ns(V(p.x*1.7f,p.y*1.9f,5))+.3f*ns(mul(p,6)));s.a*=1-.7f*(1-ss(0,.018f,c));}else{float st=ss(.1f,.45f,fbm(V(p.x*1.1f,p.y*1.1f,8),3));int bd=scene==S_HEAD&&p.z>.7f;s.a*=1-(bd?.2f:.55f)*st;s.r=(bd?.35f:.5f)*st;if(scene==S_BURN){v3 q=burnSp(p);float c=cres(q);float so=cresM(q)*ss(.35f,.95f,1-ss(-.05f,.06f,c)+.6f*ns(mul(q,7)));s.a=1.08f+.12f*N;s.r=0;s.r=.95f*so;s.a*=1-.5f*so;}if(cut_>0&&(scene==S_HANDL||scene==S_HANDS)){v3 q;if(scene==S_HANDL)q=handSpaceL(p);else{q=rz(V(-(p.x+.95f),p.y+1.45f,p.z),-.14f);q=rx(q,-.15f);}float t=len(sub(q,add(HB.s[0].b,V(0,.07f,-.03f))));if(q.y>-.3f){s.a=1.12f+.12f*N;s.r=0;}float so=1-ss(.03f,.13f,len(sub(q,add(HB.s[0].b,V(.03f,-.03f,.13f))))+.05f*ns(mul(q,9)));s.r=fmaxf(s.r,so);s.a*=1-.62f*so;(void)t;}if(bd)s.a=fmaxf(s.a,.8f);}break;
 case TILE:s.a=.38f+.3f*N-.25f*ss(.0f,.5f,fbm(V(p.x*2,p.y*.5f,3),3));s.g=.35f;s.r=.3f*ss(.1f,.5f,N);break;
 case IRON:s.a=.12f+.08f*N;s.g=.5f;s.r=.2f*ss(0,.4f,N);break;
 case ICE:s.a=.15f+.12f*N;s.g=.55f;s.r=.35f*ss(.1f,.5f,fbm(mul(p,1.1f),3));break;
 case VEG:s.a=(clean_>.5f?.85f:.5f)+.3f*N-.15f*(p.x>.4f);s.g=.3f;break;
 case RIND:s.a=scene==S_GARN?.9f:clean_>.5f?1.0f+.12f*N:.40f+.35f*N;if(clean_>.5f)s.y=.14f;s.g=.25f;if(scene==S_GARN)s.y=.35f;break;
 case INKY:s.a=.07f+.05f*N;s.g=.4f;break;
 case DARK:s.a=.02f;s.g=0;break;
 case GLASS:s.a=.10f;s.g=1;break;
 }s.a=cl(s.a,.01f,1.15f);s.r=cl(s.r,0,1);return s;}

/* what is outside the porthole, 0..1 */
static float sea(float x,float y,float*yel,float*red){int n=night_;float u=x,v=y-.75f;float w=.10f*fbm(V(u*2.4f,v*7,n),4);*yel=0;*red=0;
 if(n<=4){float hz=-.12f+(n==3?.18f*u:n==4?-.25f*u:.03f*u);float s=v>hz?.42f-.10f*n+.20f*fbm(V(u*1.4f,v*3,n+3),4):.05f+.5f*ss(.05f,.12f,w)*(.5f-.08f*n);if(n<=3)s+=.5f*gs(hypotf(u-.35f+.25f*n,v-.42f),.09f+.02f*n);if(v<hz&&n<4)s+=.4f*gs(u-.35f+.25f*n+w,.10f)*(ns(V(u*6,v*22,1))>0);return s;}
 if(n==5){float s=.10f+.18f*ss(.2f,1.1f,v)+.12f*fbm(V(u*2,v*2,1),4);for(int i=0;i<4;i++){float cx=-.7f+.45f*i,cy=-.35f+.1f*(i%2);float b=hypotf((u-cx)*1.6f,v-cy)-.14f;float f=.62f*(1-ss(-.05f,.03f,b));f*=ss(.028f,.045f,hypotf(fabsf(u-cx)-.045f,(v-cy-.02f)*.8f))*ss(.022f,.036f,hypotf((u-cx)*.7f,v-cy+.075f));s=fmaxf(s,f*(.55f+.12f*i));s+=.16f*(1-ss(-.02f,.10f,fmaxf(fabsf(u-cx)-.10f,fabsf(v-cy+.44f)-.24f)));}return s;}
 if(n==6){float r=hypotf(u*.9f,v*1.25f);float s=.55f*(1-ss(.62f,.95f,r))+.15f*fbm(V(u*5,v*5,1),3);s*=ss(.30f,.36f,hypotf(u,v));float ir=hypotf(u,v);if(ir<.36f)s=.28f+.25f*ns(V(atan2f(v,u)*13,ir*5,1));s*=ss(.13f,.17f,hypotf(u*2.2f,v*.7f));s+=.8f*gs(hypotf(u+.17f,v-.2f),.045f);*red=.55f*(1-ss(.0f,.06f,fabsf(ns(V(u*5,v*6,4)))))*ss(.36f,.5f,ir)+.1f;return s;}
 *yel=1;float s=.75f+.2f*fbm(V(u*1.5f,v*2,1),3);s*=ss(.16f,.18f,hypotf(u+.38f,v-.45f));s*=ss(.09f,.105f,hypotf(u-.12f,v-.58f));float hz=-.28f;float t=1e9;for(int i=0;i<7;i++){float cx=-.8f+.27f*i+.22f*hs(i,6,4)-.1f,h=.10f+.75f*hs(i,4,4)*hs(i,5,4);t=fminf(t,fmaxf(fabsf(u-cx+.05f*(v-hz)*(i%2?1:-1))-(.03f+.06f*hs(i,8,4))*(1-(v-hz)/(h*1.3f)),v-hz-h));}s*=ss(-.005f,.012f,t);if(v<hz)s=.12f+.45f*(ns(V(u*3,v*26,1))>.1f)*(.4f+.6f*gs(u,.5f));return s;}

static v3 camO,camF,camR,camU;static float camD;
int main(int c,char**v){
 const char*sn[]={"head","item","handl","handr","pieces","pan","plate","nine","galley","cloche","boat","title","hands","garn","burn","dish","board","corr","deck","wall","radio","pool","ball","table"};
 for(int i=0;i<24;i++)if(!strcmp(v[1],sn[i]))scene=i;int W=atoi(v[3]);
 int top=scene==S_ITEM||scene==S_HANDL||scene==S_HANDR||scene==S_PIECES||scene==S_PAN||scene==S_PLATE||scene==S_HANDS||scene==S_GARN||scene==S_BURN||scene==S_DISH||scene==S_BOARD;
 if(top){hw_=2.3f;cx_=0;cy_=0;}
 #define A(n,d) if(!strncmp(v[i],#n "=",strlen(#n)+1))n##_=atof(strchr(v[i],'=')+1);
 for(int i=4;i<c;i++){PR(A)}
 makeHand(&HA,scene==S_HANDR,0);makeHand(&HB,0,1);makeFinger();makeFive();
 if(top){float t=close_>.5f?-.66f:-.42f;if(scene==S_DISH)t=-.60f;if(scene==S_HANDS)t=-.1f;camF=norm(V(0,-sinf(t),-cosf(t)));}else camF=V(0,0,-1);
 if(scene==S_CLOCHE)camF=norm(V(0,-.22f,-1));if(scene==S_BOAT)camF=norm(V(0,-.12f,-1));
  int room=scene==S_CORR||scene==S_DECK||scene==S_BALL||scene==S_TABLE;if(scene==S_BALL)camF=norm(V(0,-.10f,-1));if(scene==S_TABLE)camF=norm(V(0,-.24f,-1));if(scene==S_POOL)camF=norm(V(0,.26f,-1));if(scene==S_WALL)camF=norm(V(.16f,0,-1));camR=norm(cross(camF,V(0,1,0)));camU=cross(camR,camF);camD=room?3.6f:14;v3 tg=V(cx_,cy_,top?.2f:0);camO=sub(tg,mul(camF,camD));
 LD=norm(V(lx_,ly_,lz_));if(top)LD=norm(V(lx_-.1f,ly_*.8f,lz_+.25f));
 int n=W*W;float*T=calloc(n,4),*RD=calloc(n,4),*YL=calloc(n,4),*AL=calloc(n,4),*DX=calloc(n,4),*DY=calloc(n,4),*Z=calloc(n,4),*FR=calloc(n,4),*FG_=calloc(n,4),*FB=calloc(n,4),*HL=calloc(n,4);int sprite=scene==S_HANDL||scene==S_HANDR||scene==S_PIECES||scene==S_GARN||only_>.5f;
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<W;j++)for(int i=0;i<W;i++){int id=j*W+i;float sx=((i+.5f)/W*2-1)*hw_,sy=(1-(j+.5f)/W*2)*hw_;v3 tgt=add(tg,add(mul(camR,sx),mul(camU,sy)));v3 rd=norm(sub(tgt,camO));
  float t=room?.05f:camD-5.0f;int m=0,hit=0;float mx=camD+(room?34:scene==S_BOAT?14:7);for(int s=0;s<(room?320:170);s++){float d=map(add(camO,mul(rd,t)),&m);if(d<.0016f){hit=1;break;}t+=d*.72f;if(t>mx)break;}
  Z[id]=t;float a0=.6f+.5f*fbm(V(sx*.9f,sy*.9f,seed_),2);DX[id]=cosf(a0);DY[id]=sinf(a0);
  if(scene==S_TITLE){float wl=.93f+.012f*sinf(sx*9)+.01f*ns(V(sx*7,1,1));if(sy>wl){float k=.07f+.62f*gs(sy-wl,.22f)+.12f*fbm(V(sx*.9f,sy*5,2),4);
    float X=(sx-.05f)/1.75f,Y=(sy-wl)/1.75f;float s=1e9;s=fminf(s,fmaxf(fabsf(X)-.36f-.14f*Y*2,Y-.075f));s=fminf(s,fmaxf(fabsf(X+.01f)-.25f,Y-.125f));s=fminf(s,fmaxf(fabsf(X)-.17f,Y-.165f));for(int f=0;f<3;f++)s=fminf(s,fmaxf(fabsf(X-(f-1)*.105f-.0f)-.026f,Y-.25f));
    if(s<0){k=.02f;if((fabsf(Y-.10f)<.011f&&fabsf(X)<.23f)||(fabsf(Y-.145f)<.010f&&fabsf(X)<.15f)||(fabsf(Y-.050f)<.010f&&fabsf(X)<.33f)){float w=X*38;if(fabsf(w-floorf(w)-.5f)<.27f)k=1.1f;}}
    float sk=fbm(V((sx-Y*1.6f)*3,Y*4,7),4);if(Y>.22f)k*=1-.6f*ss(.0f,.4f,sk)*gs(sx-.05f-(Y-.22f)*1.4f,.22f);T[id]=k;DX[id]=1;DY[id]=.12f*sinf(sx*4);continue;}
   if(sy>wl-.035f){T[id]=.8f*gs(sx-.05f,.75f)+.15f;DX[id]=1;DY[id]=0;continue;}}
  if(!hit){float bgk=.035f+.05f*fbm(V(sx*1.2f,sy*1.2f,seed_*3),4);
   if(scene==S_BOAT){float h=sy+.42f;bgk=.04f+.5f*gs(h,.10f)*(.6f+.4f*gs(sx-.7f,.9f))+.10f*fbm(V(sx*.8f,sy*4,2),4)*(1+gs(h,.5f));DX[id]=1;DY[id]=.05f;}
    if(scene==S_DECK){float vx=sy-.10f,h=vx;int yl=night_>=6;bgk=yl?.62f*ss(-.1f,.5f,h)+.25f:.05f+.10f*fbm(V(sx*.9f,sy*2.2f,3),4)+.45f*gs(h,.05f);float mo=hypotf(sx-.95f,sy-1.15f);if(!yl){bgk+=.9f*ss(.21f,.19f,mo)*(.8f+.3f*fbm(V(sx*6,sy*6,1),3))+.25f*gs(mo,.35f);}else{YL[id]=1;bgk*=ss(.17f,.19f,hypotf(sx-.55f,sy-1.25f))*ss(.10f,.115f,hypotf(sx-1.05f,sy-1.42f));float tt=1e9;for(int i=0;i<9;i++){float cx=-1.9f+.48f*i+.2f*hs(i,6,4),hh=.18f+.95f*hs(i,4,4)*hs(i,5,4);tt=fminf(tt,fmaxf(fabsf(sx-cx)-(.04f+.07f*hs(i,8,4))*(1-h/(hh*1.3f)),h-hh));}bgk*=ss(-.005f,.014f,tt);}DX[id]=1;DY[id]=.06f;}
   T[id]=sprite?0:bgk;continue;}
  v3 p=add(camO,mul(rd,t));int k;float e=.0022f;v3 N=norm(V(map(add(p,V(e,0,0)),&k)-map(sub(p,V(e,0,0)),&k),map(add(p,V(0,e,0)),&k)-map(sub(p,V(0,e,0)),&k),map(add(p,V(0,0,e)),&k)-map(sub(p,V(0,0,e)),&k)));
  map(p,&m);mt s=surf(p,m,N);AL[id]=1;RD[id]=s.r;YL[id]=s.y;FR[id]=s.R;FG_[id]=s.G;FB[id]=s.B;
  v3 LDs=LD;float att=1;if(scene==S_CORR||scene==S_BALL||scene==S_TABLE){v3 lp=lampAt(p);if(scene==S_TABLE){lp=V(0,.35f,cl(p.z,-9.5f,-1.2f));}v3 l=sub(lp,p);float dl=len(l);LDs=mul(l,1/dl);att=scene==S_CORR?7.f/(.5f+dl*dl*.95f):scene==S_BALL?34.f/(2.f+dl*dl*.75f):4.6f/(.5f+dl*dl*.9f);if(scene==S_CORR){int li=floorf(p.z/LSP);if(li==-3)att*=.15f;}}
#define LD LDs
  float sh=1,q=.02f;v3 so=add(p,mul(N,.012f));for(int z=0;z<34;z++){float d=map(add(so,mul(LD,q)),&k);sh=fminf(sh,9*d/q+.05f);if(sh<.02f){sh=0;break;}q+=cl(d,.025f,.25f);if(q>3.4f)break;}sh=cl(sh,0,1);
  float ao=0,sc=1;for(int z=1;z<6;z++){float h=.035f*z*z*.55f+.02f;ao+=(h-map(add(p,mul(N,h)),&k))*sc;sc*=.72f;}ao=cl(1-1.9f*ao,0,1);
  float df=cl(dot(N,LD),0,1),fr=powf(1-cl(-dot(N,rd),0,1),2.5f);v3 hh=norm(sub(LD,rd));float sp=powf(cl(dot(N,hh),0,1),mix(12,70,s.g))*s.g;
  v3 rl=norm(V(.9f,.15f,-.25f));float rim=cl(dot(N,rl),0,1)*fr;
  float amb=.10f+.05f*N.y;float o=s.a*(1.15f*df*sh+amb*ao+.55f*rim*ao)+sp*sh*1.0f+.12f*s.g*fr*ao;
  if(scene==S_DISH&&(m==EYE||m==BONE))o+=s.a*.42f*(.5f+.5f*ao);
  if(s.R>0){float wrap=cl(dot(N,LD)*.72f+.28f,0,1);o=s.a*(.98f*wrap*(.60f+.40f*sh)+.46f*ao);HL[id]=cl(powf(cl(dot(N,hh),0,1),46)*1.1f*sh*s.g+.30f*fr*ao*s.g,0,1);}
#undef LD
  if(att!=1){float amb2=s.a*(scene==S_BALL?.20f:.15f)*ao;o=(o-s.a*amb*ao)*fminf(att,3.0f)+amb2*(p.z>-16?1:.4f);if(m==LAMP)o=1.6f;}
  if(scene==S_POOL&&m!=NONE){float c=fabsf(ns(V(p.x*1.6f,p.y*1.6f,3))+.5f*ns(V(p.x*3.3f+4,p.y*3.3f,5)));float ca=ss(.12f,.0f,c);o=o*(.50f+.25f*ca)+.16f*ca*(p.z<.2f);if(p.z<-.2f)RD[id]*=.35f;}
  if(scene==S_HEAD&&crowd_>0&&m==MASK)o=.30f*o+.02f;
  if(scene==S_GALLEY&&m==GLASS&&p.z<-1.38f){float y,r;o=sea(p.x,p.y,&y,&r);YL[id]=y;RD[id]=r;}
  if(scene==S_TITLE){float murk=ss(-3.6f,-1.2f,sy)*(1-.90f*ss(-1.1f,-.05f,sy));o=o*(.12f+.88f*murk)*.95f+.03f*fbm(V(sx*2,sy*6,3),3);}
  T[id]=o*(.35f+.65f*ao)*expo_;
  // scratch direction follows the form: around it, not along its slope
  float nx=dot(N,camR),ny=dot(N,camU),l=hypotf(nx,ny);float w=ss(.08f,.35f,l);float ax=-ny/(l+1e-5f),ay=nx/(l+1e-5f);if(ax*DX[id]+ay*DY[id]<0){ax=-ax;ay=-ay;}DX[id]=mix(DX[id],ax,w);DY[id]=mix(DY[id],ay,w);l=hypotf(DX[id],DY[id])+1e-5f;DX[id]/=l;DY[id]/=l;
 }
 // edges: dark crease where depth breaks
 float*E2=calloc(n,4);for(int j=2;j<W-2;j++)for(int i=2;i<W-2;i++){int id=j*W+i;float z=Z[id],g=0;for(int b=-2;b<=2;b+=2)for(int a=-2;a<=2;a+=2)g=fmaxf(g,z-Z[id+b*W+a]);E2[id]=ss(.10f,.35f,g);}
 // LIC: noise smeared along the scratch direction, twice (second one crossed)
 unsigned sd=seed_*977+scene*131+item_*17+night_*7+mut_*5+1;float*NZ=malloc(n*4);for(int i=0;i<n;i++){sd=sd*1664525u+1013904223u;NZ[i]=(sd>>8&0xffff)/65535.f;}
 float*Lc[2];int LEN=W/42;for(int q=0;q<2;q++){float*o=Lc[q]=malloc(n*4);
  #pragma omp parallel for
  for(int j=0;j<W;j++)for(int i=0;i<W;i++){float s=0;int cn=0;for(int g=-1;g<=1;g+=2){float x=i,y=j;for(int k=0;k<(q?LEN*3/5:LEN);k++){int a=x+.5f,b=y+.5f;if(a<0||b<0||a>=W||b>=W)break;s+=NZ[b*W+a];cn++;float dx=DX[b*W+a],dy=-DY[b*W+a];if(q){float tt=dx*.45f-dy*.89f;dy=dx*.89f+dy*.45f;dx=tt;}x+=g*dx;y+=g*dy;}}o[j*W+i]=s/cn;}
  // equalise
  float*h=calloc(4096,4);for(int i=0;i<n;i++)h[(int)(cl(o[i],0,.9999f)*4096)]++;for(int i=1;i<4096;i++)h[i]+=h[i-1];for(int i=0;i<n;i++)o[i]=h[(int)(cl(o[i],0,.9999f)*4096)]/n;free(h);}
 FILE*f=fopen(v[2],"wb");fprintf(f,"P7\nWIDTH %d\nHEIGHT %d\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n",W,W);
 for(int j=0;j<W;j++)for(int i=0;i<W;i++){int id=j*W+i;float t=T[id]*(1-.75f*E2[id]);float x=(i+.5f)/W*2-1,y=(j+.5f)/W*2-1;
  if(!sprite){float r=powf(powf(fabsf(x),3.f)+powf(fabsf(y),3.f),1/3.f);t*=1-ss(.72f,.99f,r+.05f*fbm(V(x*4,y*4,seed_),3));}
  t=t/(1+.28f*t);t=powf(cl(t,0,1),.86f);
  float a=ss(-.20f,.20f,t*1.12f-(1-Lc[0][id])),b=ss(-.22f,.22f,t*1.25f-.12f-(1-Lc[1][id]));
  float s=.60f*a+.40f*b;float k=.44f*t+.62f*s*ss(0,.16f,t+.03f);
  if(FR[id]>0)k=.80f*t+.30f*s*ss(0,.16f,t+.03f);
  k*=.93f+.14f*NZ[id];if(NZ[(id*7+13)%n]>.9985f)k*=.2f;                                       // pits
  k=cl(k,0,1);float R=RD[id],Y=YL[id];float cr=mix(222,186,R),cg=mix(211,70,R),cb=mix(188,52,R);cr=mix(cr,232,Y);cg=mix(cg,184,Y);cb=mix(cb,20,Y);
  if(FR[id]>0){cr=FR[id];cg=FG_[id];cb=FB[id];k=cl(k*1.06f,0,1);{float w=(1-k)*(1-k);cg*=1-.22f*w;cb*=1-.50f*w;cr*=1+.10f*w;}float h=HL[id]*(.55f+.45f*Lc[0][id]);cr=mix(cr,255,h);cg=mix(cg,250,h);cb=mix(cb,232,h);k=fmaxf(k,h);}
  unsigned char px[4]={11+(cr-11)*k,10+(cg-10)*k,9+(cb-9)*k,255};if(sprite){float al=0;for(int b1=-1;b1<=1;b1++)for(int a1=-1;a1<=1;a1++){int q=cl(j+b1,0,W-1),r=cl(i+a1,0,W-1);al+=AL[q*W+r]/9;}float ed=1-ss(.86f,.99f,fmaxf(fabsf(x),fabsf(y)));px[3]=255*al*ed;}
  fwrite(px,4,1,f);}
 fclose(f);return 0;}
