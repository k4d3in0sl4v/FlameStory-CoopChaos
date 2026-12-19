struct Vec{float x,y,z;};
static P me,car;
static int maxArmor=100;
static ULONGLONG lastFrame;
static bool on[600];
static int role();
static float elapsedFx[600];
static unsigned seeds[600];
static unsigned sample(unsigned seed,unsigned frame){
 unsigned x=seed+frame*0x9e3779b9u;x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);
}
static unsigned roll(int id,float hz){return sample(seeds[id],unsigned(elapsedFx[id]*hz));}
static void shake(Vec& v,unsigned key,float step){
 auto noise=[&](int n){return (int(sample(key,n)&32767)-16383)*step;};
 v.x+=noise(1)*1e-7f;v.y+=noise(2)*1e-7f;v.z+=noise(3)*1e-6f;
}
struct Pool{P data,flags;int count;};
static Vec pos(P p){P m=at<P>(p,20);return m?at<Vec>(m,48):at<Vec>(p,4);}
static unsigned ref(P p,bool vehicle){
 auto pool=*(Pool**)(vehicle?0xB74494:0xB74490);
 if(!pool||!p)return 0;
 unsigned step=vehicle?0xa18:0x7c4,d=(unsigned)p-(unsigned)pool->data,i=d/step;
 if(d%step||i>=(unsigned)pool->count||pool->flags[i]>=128)return 0;
 return ((i+1)<<8)|pool->flags[i];
}
struct Restore{unsigned before,written,mask,token;int len;P obj;bool vehicle,live;};
static std::map<P,Restore> changes;
void hold(P addr,unsigned value,int len=4,unsigned mask=~0u,P obj=nullptr,bool vehicle=false){
 unsigned token=obj?ref(obj,vehicle):0;if(obj&&!token)return;
 unsigned now=0;memcpy(&now,addr,len);
 if(len==1)mask&=255;if(len==2)mask&=65535;
 auto& c=changes[addr];
 if(c.len==0||token!=c.token)c={now,now,mask,token,len,obj,vehicle,false};
 c.live=true;c.written=(now&~mask)|(value&mask);memcpy(addr,&c.written,len);
}
void holdf(P addr,float f){unsigned u;memcpy(&u,&f,4);hold(addr,u);}
void beginFx(){for(auto& kv:changes)kv.second.live=false;memset(on,0,sizeof on);}
void finishFx(){
 for(auto it=changes.begin();it!=changes.end();){
  auto& c=it->second;
  if(c.live){++it;continue;}
  if(!c.obj||ref(c.obj,c.vehicle)==c.token){
   unsigned now=0;memcpy(&now,it->first,c.len);
   if(!((now^c.written)&c.mask)){now=(now&~c.mask)|(c.before&c.mask);memcpy(it->first,&now,c.len);}
  }
  it=changes.erase(it);
 }
}
void applyPad(short* k=(short*)0xb73458,float* mouse=(float*)0xb73424){
 static short ring[512][24];static int idx;static ULONGLONG stamp[512];
 auto now=GetTickCount64();idx=(idx+1)%512;stamp[idx]=now;memcpy(ring[idx],k,48);
 int delay=on[514]?500:on[515]?100:on[516]?1000:0;
 if(delay){
    int j=idx;for(int i=0;i<511&&stamp[j]+delay>now;++i)j=(j+511)%512;
    if(stamp[j]+delay+150>now)memcpy(k,ring[j],48);
 }
 if(on[376]||on[54])mouse[0]=mouse[1]=0;else if(on[534]){mouse[0]=-mouse[0];mouse[1]=-mouse[1];}
 if(on[54]){memset(k,0,48);return;}
 if(on[116]&&!car){k[14]=255;on[116]=false;}
 if(on[96]&&!car)k[16]=0;
 if(on[169])k[0]=0;if(on[170])k[1]=0;
 if(on[172]&&!car){k[14]=k[16]=0;k[21]=255;}
 if(on[173])k[17]=255;if(on[174])k[6]=255;if(on[175])k[19]=255;
 if(on[176])k[17]=0;if(on[177])k[6]=0;if(on[178])k[19]=0;
 if(on[231]){mouse[0]=-mouse[0];if(car)std::swap(k[5],k[7]);k[0]=-k[0];k[2]=-k[2];}
 if(on[376])k[2]=k[3]=0;
 if(on[534]){k[2]=-k[2];k[3]=-k[3];}
 if(on[230]){auto n=roll(230,50);for(int i=0;i<4;i++)k[i]+=(n&(1<<i))?1:-1;}
 if(on[428]&&!car){
  float r=hypotf(k[0],k[1]);if(r>12.8f){float a=roundf(atan2f(k[1],k[0])/.78539816f)*.78539816f;
   k[0]=std::clamp(int(roundf(r*cosf(a))),-128,128);k[1]=std::clamp(int(roundf(r*sinf(a))),-128,128);}
 }
 if(!car)return;
 if(on[175])k[5]=k[7]=255;if(on[178])k[5]=k[7]=0;
 if(on[132])k[0]+=64;
 if(on[133])k[0]-=64;
 if(on[171]||on[83])k[16]=255;
 if(on[179])k[14]=k[6]=0;
 if(on[225])k[16]/=2;
 if(on[226])k[14]/=2;
 if(on[269]){int m=roll(269,.5f)%3;if(m!=2)k[0]=m?-abs(k[0]):abs(k[0]);}
 if(on[306])k[6]=255;
 if(on[354]){k[14]=std::max(k[14],k[16]);k[16]=0;}
 if(on[371])k[0]=0;if(on[372])k[0]/=2;
 if(on[389])k[0]=-k[0];
}
static bool grounded(P vehicle){
 auto table=at<P>(vehicle,0);
 if(!table)return false;
 auto contacts=at<int(__thiscall*)(P)>(table,0xdc);
 return contacts&&contacts(vehicle)>0;
}
void nearby(int id,bool veh,float dt,int seed,bool first){
 auto pool=*(Pool**)(veh?0xb74494:0xb74490);if(!pool||!pool->data||pool->count>20000)return;
 auto a=pos(me);
 for(int i=0;i<pool->count;++i){
  if(pool->flags[i]&128)continue;
  P p=pool->data+i*(veh?0xa18:0x7c4);
  if((p==car&&(id==34||id==422||id==106||id==228||id==229))||p==me||p[0x2f]!=me[0x2f])continue;
  if(veh){if(p[0x4a4]!=1&&p[0x4a4]!=3&&p!=car)continue;}
  else if(at<int>(p,0x598)<4||p[0x484]==2||at<float>(p,0x540)<=0)continue;
  if(veh&&p!=car&&(id==34||id==39||id==106||id==228||id==229||id==422||id==343||id==243||id==244||id==245||id==262||id==165||id==168||id==425||id==426||id==444)){
   P driver=at<P>(p,0x460);if(driver&&ref(driver,false)&&at<int>(driver,0x598)<4)continue;
  }
  auto b=pos(p);float x=b.x-a.x,y=b.y-a.y,z=b.z-a.z,r=sqrtf(x*x+y*y+z*z);
  if(!(r<110))continue;
  auto& v=at<Vec>(p,0x44);
  switch(id){
  case 84:{
    BYTE c=1+((int)(elapsedFx[id]*9)+seed)%125;
    hold(p+0x434,c,1,255,p,true);hold(p+0x435,c,1,255,p,true);break;}
  case 166:case 217:case 537:if(id!=537||fmodf(elapsedFx[id],.5f)>.25f)hold(p+0x1c,0,4,128,p,veh);break;
  case 46:case 477:case 558:hold(p+0x40,0xfc0000,4,0xfc0000,p,veh);break;
  case 139:hold(p+0x71a,1,1,255,p,false);break;
  case 209:case 351:hold(p+0x4f8,id==209?3:1,4,~0u,p,true);break;
  case 39:at<Vec>(p,0x50)={.01f,.01f,.01f};break;
  case 34:if(veh||!(p[0x46d]&1))shake(v,roll(34,50)+i,*(float*)0xb7cb5c);break;
  case 422:v.x+=.006f*(*(float*)0xb7cb5c);break;
  case 106:case 228:case 229:if(veh||!(p[0x46d]&1))v.z+=(id==106?1:id==228?-1:-9)*.008f*(*(float*)0xb7cb5c);break;
  case 48:case 343:if(first&&(!veh?!(p[0x46d]&1):true))v.z=10.f;break;
  case 243:case 244:case 245:if(grounded(p))v.z=id==243?.2f:id==244?.05f:.8f;break;
  case 262:v.z=std::clamp((a.z+3-b.z)*.15f,-.18f,.18f);break;
  case 165:case 168:case 425:case 426:case 444:
   if(r>1&&r<(id==168?25:45)&&p!=car&& (veh||!(p[0x46d]&1))){
    float w=(id==168?1.f:-1.f)*(id==444?5.f:1.5f)*dt/r;
    v.x=std::clamp(v.x+w*x,-2.f,2.f);v.y=std::clamp(v.y+w*y,-2.f,2.f);
   }break;
  }
 }
}
#include "game-commands.h"
int effect(lua_State*l){
 int id=lua_tointeger(l,1),seed=lua_tointeger(l,3);bool first=lua_toboolean(l,2);
 float dt=lua_tonumber(l,4),age=lua_tonumber(l,5);
 if(!me||id<=0||id>=600)return 0;
 if(first)switch(id){
  case 346:case 544:case 545:case 113:case 367:case 38:case 60:case 61:case 62:case 63:case 72:case 82:case 87:case 114:case 127:case 149:case 151:case 157:case 159:case 233:case 373:case 374:case 379:case 481:
    if(queueFx.size()<24)queueFx.push_back({id,seed,me,car,lastFrame});break;
 }
 on[id]=true;elapsedFx[id]=age;seeds[id]=seed;
 P p=car?car:me;auto& v=at<Vec>(p,0x44);
 auto& hp=at<float>(me,0x540);auto& armor=at<float>(me,0x548);
 float maxhp=std::clamp(at<float>(me,0x544),100.f,1000.f);
 auto boost=[&](float f){float s=hypotf(v.x,v.y);if(s>.005f&&s<2.5f){float k=std::min(f,2.5f/s);v.x*=k;v.y*=k;}};
 switch(id){
 case 35:if(first)v={-v.x,-v.y,-v.z};break;
 case 36:hold((P)0xba6769,0,1);hold((P)0xbaa3fb,1,1);break;
 case 118:if(first)for(int n=0;n<13;n++)at<int>(me,0x5ac+n*28)=25000;break;
 case 37:case 347:if(me[0x718]<13){
   P w=me+0x5a0+me[0x718]*28;
   if(id==347)at<int>(w,12)=500;
   else at<int>(w,8)=std::min(at<int>(w,8),1);
 }break;
 case 52:if(first)armor=maxArmor;break;
 case 64:if(first)hp=maxhp;break;
 case 65:if(first)hp=1000.f;break;
 case 67:if(first)v.z=10.f;break;
 case 71:if(first)hp=0;break;
 case 78:case 143:case 356:case 408:
    holdf((P)0xb7cb64,id==78?.5f:id==143?2.f:id==356?.25f+(roll(id,.5f)%20)/10.f:std::max(.1f,sqrtf(v.x*v.x+v.y*v.y+v.z*v.z)*5));break;
 case 79:hold((P)0xb7015c,10);break;case 140:case 141:case 352:case 353:{
    int m=id==140?260:id==141?980:id==352?720:0;
    if(first){*(BYTE*)0xb70153=m/60;*(BYTE*)0xb70152=m%60;}break;}
 case 220:case 368:case 369:case 370:{
    int w=id==220?1:id==368?16:id==369?19:seed%21;
    if(first)for(unsigned a:{0xc8131c,0xc81320})*(short*)a=w;
    break;}
 case 101:if(car){v={};at<Vec>(p,0x50)={};}break;
 case 105:case 106:case 228:case 229:case 358:case 359:
    if((id==106||id==228||id==229)){nearby(id,true,dt,seed,first);nearby(id,false,dt,seed,first);}
    if((id!=105&&id!=358&&id!=359)||car){
      float g=(id==105||id==106)?1:((id==228||id==359)?-1:-9);
      v.z=std::clamp(v.z+g*.008f*std::clamp(*(float*)0xb7cb5c,0.f,3.f),-3.f,3.f);
    }break;
 case 114:if(car&&first)at<float>(car,0x4c0)=1000;break;
 
  case 144:if(car&&first){P m=at<P>(car,20);if(m){auto f=at<Vec>(m,16);v={2*f.x,2*f.y,2*f.z};}}break;
 case 80:case 81:if(car&&first)at<float>(car,0x4b0)=id==80?0:15;break;
 case 158:at<float>((P)0xb7cd98,0x1c)=400.f;break;
 case 538:if(at<P>(me,0x480))((void(__thiscall*)(P))0x60a8a0)(me);break;
 case 145:if(first)hp=std::max(0.f,hp-33);break;
 case 146:case 147:case 154:{
   BYTE n=*(BYTE*)0xb6f081;if(n<3)holdf((P)(0xb6f028+0x174+n*0x238+0xb4),id==146?120:id==147?15:70);
   break;}
 case 151:case 150:case 477:hold(me+0x40,0xfc0000,4,0xfc0000,me);if(id==477){nearby(id,false,dt,seed,first);nearby(id,true,dt,seed,first);}break;
 case 153:if(first)armor=0;break;
 case 164:if(car&&((short*)0xb73458)[18]&&at<P>(car,20))v=at<Vec>(at<P>(car,20),16);break;
 case 201:hold((P)0xbaa3fb,1,1);break;
 case 227:if(car&&first){car[0x434]=seed%126;car[0x435]=(seed/126)%126;}break;
 case 240:v.z=.08f;break;
 case 250:if(first)v={};break;
 case 252:if(car&&at<P>(p,20)){auto u=at<Vec>(at<P>(p,20),32);at<Vec>(p,0x50)={u.x*.5f,u.y*.5f,u.z*.5f};}break;
  case 268:holdf((P)0xb7cb64,.01f);break;
 case 200:case 206:case 207:case 386:case 492:{
    int slot=id==200?48:id==206?28:id==207?34:id==386?27:52;
    hold((P)0x969130+slot,1,1);break;}
 case 315:if(!car&&((short*)0xb73458)[16])boost(1+dt*3);break;
 case 349:if(car&&at<P>(car,20)&&(at<int>(car,0x594)!=0||car[0x961])){auto f=at<Vec>(at<P>(car,20),16);v={f.x*.2f,f.y*.2f,f.z*.2f};}break;
 case 422:if(car)v.x+=.006f*(*(float*)0xb7cb5c);nearby(id,true,dt,seed,first);break;
 case 475:if(car)hold(car+0x40,0xfc0000,4,0xfc0000,car,true);break;
 case 491:hold((P)0x969130+60,1,1);if(!car&&v.z>.12f&&v.z<.3f&&((short*)0xb73458)[14])v.z=.65f;break;
 case 511:hold(me+0x46c,0x40000,4,0x40000,me);hp=std::max(0.f,hp-.03f*(*(float*)0xb7cb5c));break;
 case 543:{static float cap;if(first)cap=hp;cap=std::min(hp,cap);if(cap>0)hp=cap;break;}
 case 34:shake(v,roll(id,50),*(float*)0xb7cb5c);{nearby(id,true,dt,seed,first);nearby(id,false,dt,seed,first);}break;
 case 46:case 48:case 139:case 217:nearby(id,false,dt,seed,first);break;
 case 165:case 168:case 425:case 444:{nearby(id,true,dt,seed,first);nearby(id,false,dt,seed,first);}break;
 case 39:case 343:case 243:case 244:case 245:case 262:case 426:nearby(id,true,dt,seed,first);
    break;
 case 84:case 166:case 209:case 351:case 537:case 558:nearby(id,true,dt,seed,first);break;
 }
 return 0;
}







