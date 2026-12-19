#define NOMINMAX
#include <windows.h>
#include <string_view>
#include <cstdio>
#include <cmath>
#include "lua.hpp"
using P=unsigned char*;
static P base;
static lua_State* L;
static bool failed,attached,installed,initialized;
static P renderer;
static char folder[MAX_PATH],ini[MAX_PATH],script[MAX_PATH],logfile[MAX_PATH];
template<typename T>T& at(P p,int off){return *(T*)(p+off);}
template<typename T>T fn(int offset){return (T)(base+4096+offset);}
void report(const char* msg){
 if(auto f=fopen(logfile,"w")){fprintf(f,"%s\n",msg);fclose(f);}
}
int draw(lua_State* l){
 float x=luaL_checknumber(l,1),y=luaL_checknumber(l,2);
 unsigned color=luaL_checkinteger(l,3);
 if(lua_type(l,4)==LUA_TSTRING)
 fn<void(__thiscall*)(P,int,float,float,std::string_view,unsigned,unsigned)>(1362896)
 (renderer,0,x,y,lua_tostring(l,4),color,5);
 else fn<void(__thiscall*)(P,float,float,float,float,unsigned)>(1354944)
 (renderer,x,y,luaL_checknumber(l,4),luaL_checknumber(l,5),color);
 return 0;
}
int setting(lua_State*l){
 auto k=luaL_checkstring(l,1);
 if(lua_gettop(l)==2)return lua_pushinteger(l,GetPrivateProfileIntA("Chaos",k,luaL_checkinteger(l,2),ini)),1;
 lua_pushboolean(l,WritePrivateProfileStringA("Chaos",k,luaL_checkstring(l,3),ini));return 1;
}
static bool owned;
void releaseMouse(P p){
 if(owned && !p[4])fn<void(__thiscall*)(P,bool)>(1341184)(p,false);
 owned=false;
}
int pointer(lua_State*l){
 P p=fn<P(*)()>(1340256)();
 if(!lua_toboolean(l,1)||p[4]||(!owned&&p[5])){
    releaseMouse(p);return 0;
 }
 if(!owned){
   fn<void(__thiscall*)(P,bool)>(1341184)(p,true);
   owned=true;
   lua_pushboolean(l,0);return 1;
 }
 if(!p[5]){owned=false;return 0;}
 lua_pushnumber(l,at<float>(p,0x2c));lua_pushnumber(l,at<float>(p,0x30));
 lua_pushboolean(l,p[0x34]);lua_pushboolean(l,p[0x35]);return 4;
}
#include <algorithm>

bool validKey(int vk){
 return (vk>=VK_F1&&vk<=VK_F12)||(vk>='A'&&vk<='Z')||(vk>='0'&&vk<='9')||
        (vk>=VK_NUMPAD0&&vk<=VK_NUMPAD9)||vk==VK_INSERT||vk==VK_DELETE||vk==VK_HOME||
        vk==VK_END||vk==VK_PRIOR||vk==VK_NEXT||vk==VK_OEM_3||vk==VK_PAUSE||vk==VK_SCROLL;
}
int key(lua_State*l){
 DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);
 int vk=luaL_checkinteger(l,1);
 if(!validKey(vk))vk=VK_F10;
 P p=fn<P(*)()>(1340256)();
 auto down=[](int k){return (GetAsyncKeyState(k)&0x8000)!=0;};
 bool recover=down(VK_CONTROL)&&down(VK_SHIFT);
 int check=recover?VK_F10:vk;
 bool hit=down(check);
 for(int *k=at<int*>(p,0x14);k!=at<int*>(p,0x18);++k)
    if(*k==check){hit=true;break;}
 static bool held=false;

 bool pressed=hit&&!held;
 held=hit;
 lua_pushboolean(l,pressed&&pid==GetCurrentProcessId()&&!p[4]&&!down(VK_MENU));return 1;
}
#include <MinHook.h>
#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include "screen.h"
static P session;
#include "effects.h"
#include "post.h"

static int role(){return !session||at<int>(session,0x170)!=2?0:session[0x1a8]==session[0x1a9]?1:2;}
using Handler=void(*)(BYTE,P);
constexpr BYTE msg=249;
static std::string incoming;
static BYTE telemetry[256]{};
static int owner=-1;
static bool available;
void receive(BYTE from,P reader){
 if(!attached)return;
 P begin=at<P>(reader,0),end=at<P>(reader,4);
 if(end<=begin||end-begin>1024||end-begin<5||memcmp(begin,"CHS2:",5))return;
 begin+=5;
 if(role()==1){
    if(from!=session[0x1a8]&&end-begin==2&&begin[0]=='H'&&begin[1]>='0'&&begin[1]<='3')telemetry[from]=begin[1];
    return;
 }
 if(role()!=2||from!=session[0x1a9]||begin==end)return;
 bool individual=*begin=='P';
 if(individual){
   if(end-begin<3||begin[1]!=session[0x1a8])return;
   begin+=2;
 }
 if(memchr(begin,10,end-begin))return;
 // Keep multiple state changes received between renders, bounded by 16 KiB.
 if(owner!=from||incoming.size()+size_t(end-begin)+2>16384)incoming.clear();
 if(!incoming.empty())incoming.push_back(char(10));
 if(individual)incoming.push_back('P');
 incoming.append((char*)begin,end-begin);
 owner=from;
}
int sendState(lua_State*l){
 size_t size;auto data=luaL_checklstring(l,1,&size);
 if(available&&size<=1019&&(role()==1||(role()==2&&size==2&&data[0]=='H'&&data[1]>='0'&&data[1]<='3'))){
   std::string pkt(1,(char)msg);pkt+="CHS2:";pkt.append(data,size);
   fn<void(__thiscall*)(P,BYTE,const char*,unsigned)>(1284480)(session+0x128,0,pkt.data(),pkt.size());
 }
 return 0;
}
static void (__thiscall *origEnd)(P);
static void (*origPad)();
void afterPad(){
 origPad();if(!attached)return;if(!failed)gameTick();
 if(!failed&&!owned&&!*(BYTE*)0xBA67A4&&me&&GetTickCount64()-lastFrame<400)applyPad();
}
void frame(){
 if(!attached||!L)return; if(!initialized){initialized=true;
   session=fn<P(*)()>(1286080)();
   auto &h=at<Handler>(session,0x1d8+4*msg);
   if(!h)h=receive;available=h==receive;
   report(available?"MoonLoader + ImGui ready, channel 249 registered":"Channel busy, multiplayer disabled");
   P site=(P)0x53BEE6;
   if(site[0]==0xe8){
      origPad=(void(*)())(site+5+at<int>(site,1));
      DWORD prot;
      if(VirtualProtect(site+1,4,PAGE_EXECUTE_READWRITE,&prot)){
         at<DWORD>(site,1)=(DWORD)&afterPad-(DWORD)(site+5);
         VirtualProtect(site+1,4,prot,&prot);FlushInstructionCache(GetCurrentProcess(),site,5);
      }
   }
 }
 lastFrame=GetTickCount64();
 me=fn<bool(*)()>(1184)()?((P(*)(int))0x56E210)(0):nullptr;
 if(me)maxArmor=*(BYTE*)(0xb7cd98+0x150);
 if(me&&(*(BYTE*)0xBA67A4||*(BYTE*)0xB5F851||at<float>(me,0x540)<=0))me=nullptr;
 car=me&&(me[0x46d]&1)?at<P>(me,0x58c):nullptr;
 if(car&&at<P>(car,0x460)!=me)car=nullptr;
 auto &networkHook=at<Handler>(session,0x1d8+4*msg);
 if(!networkHook)networkHook=receive;
 available=networkHook==receive;
 int r=role();
 if(r!=2||owner!=session[0x1a9])incoming.clear();
 beginFx();
 lua_getglobal(L,"tick");lua_pushnumber(L,lastFrame*.001);lua_pushinteger(L,available?r:-1);
 lua_pushboolean(L,me!=nullptr);lua_pushboolean(L,car!=nullptr);
 lua_pushlstring(L,incoming.data(),incoming.size());incoming.clear();
 lua_pushinteger(L,r?session[0x1a9]:-1);
 std::string reports;
 for(int i=0;i<256;i++)if(telemetry[i]){
   if(r==1){reports+=char(i);reports+=char(telemetry[i]);}
   telemetry[i]=0;
 }
 lua_pushlstring(L,reports.data(),reports.size());
 if(lua_pcall(L,7,0,0)){
   report(lua_tostring(L,-1));failed=true;releaseMouse(fn<P(*)()>(1340256)());beginFx();
 }
 finishFx();post::endFrame();
 if(started){ui::Render();renderPanel();started=false;}
}
void __fastcall finish(P self,void*){
 bool active=self[0x141];origEnd(self);
 if(active&&!failed)frame();
}
DWORD WINAPI install(void*){
 GetModuleFileNameA(nullptr,folder,MAX_PATH);
 strrchr(folder,'\\')[1]=0;
 snprintf(ini,MAX_PATH,"%sCoopChaos\\settings.ini",folder);
 snprintf(script,MAX_PATH,"%sCoopChaos\\chaos.lua",folder);
 snprintf(logfile,MAX_PATH,"%sCoopChaos\\status.log",folder);
 base=(P)GetModuleHandleA("coop.asi");
 if(!base){report("coop.asi missing");return 0;}
 auto pe=(IMAGE_NT_HEADERS*)(base+((IMAGE_DOS_HEADER*)base)->e_lfanew);
 if(pe->FileHeader.TimeDateStamp!=0x6B12B9A7||pe->OptionalHeader.SizeOfImage!=4538368||
 memcmp(base+0x14b6d0,"\x80\xb9\x41\x01\x00\x00\x01",7)){report("Unsupported SA:COOP");return 0;}
 auto target=base+0x14b6d0;
 if(MH_Initialize()!=MH_OK||MH_CreateHook(target,(void*)finish,(void**)&origEnd)!=MH_OK||MH_EnableHook(target)!=MH_OK){report("Renderer hook failed");return 0;} installed=true;
 return 0;
}
#define MODULE coopChaos
static unsigned serial;
static int detach(lua_State* l){
 auto id=(unsigned*)lua_touserdata(l,1);
 if(!id||*id!=serial||!L)return 0;
 attached=false;
 if(session&&(P)GetModuleHandleA("coop.asi")==base){
   if(owned)releaseMouse(fn<P(*)()>(1340256)());
   queueFx.clear();incoming.clear();me=car=nullptr;beginFx();finishFx();
 }
 L=nullptr;
 return 0;
}
static int activate(lua_State*l){
 attached=true;return 0;
}
extern "C" __declspec(dllexport) int luaopen_coopChaos(lua_State*l){
 if(L)return luaL_error(l,"Already running");
 HMODULE pinned=nullptr;
 if(!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,(LPCSTR)activate,&pinned))return luaL_error(l,"Could not pin bridge");
 if(!installed)install(nullptr);
 if(!installed)return luaL_error(l,"Bridge requires SA:COOP 0.3.5");
 failed=false;
 L=lua_newthread(l);luaL_ref(l,-10000);
 auto token=(unsigned*)lua_newuserdata(l,sizeof(unsigned));*token=++serial;
 lua_createtable(l,0,1);lua_pushcclosure(l,detach,0);lua_setfield(l,-2,"__gc");lua_setmetatable(l,-2);luaL_ref(l,-10000);
 lua_register(L,"filter",post::filter);
   lua_register(L,"panel",panel);lua_register(L,"pointer",pointer);lua_register(L,"key",key);
   lua_register(L,"setting",setting);lua_register(L,"sendState",sendState);
   lua_register(L,"effect",effect);lua_register(L,"overlay",overlay);

 lua_pushcclosure(l,activate,0);return 1;
}

