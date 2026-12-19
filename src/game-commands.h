// Version-pinned SA:COOP 0.3.5 script adapter. Only fixed local commands, no remote opcodes.
struct Command {
 alignas(16) BYTE data[512]{};
 Command(unsigned short op){fn<void(__thiscall*)(P,unsigned short)>(1321824)(data,op);}
 Command& i(int v){fn<P(__thiscall*)(P,int)>(1321936)(data,v);return *this;}
 Command& text(const char* key){fn<P(__thiscall*)(P,const char*)>(1322128)(data,key);return *this;}
 Command& f(float v){fn<P(__thiscall*)(P,float)>(1322032)(data,v);return *this;}
 Command& out(int& v){fn<P(__thiscall*)(P,int*)>(1322448)(data,&v);return *this;}
 void run(){fn<bool(__thiscall*)(P)>(1323088)(data);}
};
template<class Cmd> void missionBanner(int id){
 // Only presentation opcodes. M_PASSR takes a number for the respect caption.
 if(id==544)Cmd(0x00ba).text("M_FAIL").i(5000).i(1).run();
 if(id==545){
   Cmd(0x01e3).text("M_PASSR").i(3).i(5000).i(1).run();
   Cmd(0x0394).i(1).run();
 }
}
struct Request{int id,seed;P ped,vehicle;ULONGLONG time;};
static std::vector<Request> queueFx;
static void gameTick(){
 if(queueFx.empty())return;

 if(!fn<bool(*)()>(1184)()||*(BYTE*)0xba67a4||*(BYTE*)0xb5f851)return;
 auto work=std::move(queueFx);queueFx.clear();
 P ped=((P(*)(int))0x56e210)(0);
 for(auto r:work){
   if(!ped||ped!=r.ped||GetTickCount64()-r.time>4000||at<float>(ped,0x540)<=0)continue;
   if(r.id==544||r.id==545){missionBanner<Command>(r.id);continue;}
   int id=r.id,h=fn<int(*)(P)>(1314160)(ped);
   if(h<0){queueFx.push_back(r);continue;}
   bool inside=ped[0x46d]&1;
   P vehicle=inside?at<P>(ped,0x58c):nullptr;
   int weapon=id==60?34:id==61?35:id==62?16:id==63?18:id==481?38:0;
   if(weapon){
     int model=-1;Command(0x0781).i(weapon).out(model).run();
     if(model>0&&fn<bool(*)(int)>(1316592)(model)){
        Command(0x01b2).i(h).i(weapon).i(25000).run();
        ((void(*)(int))0x409c10)(model);
     } else queueFx.push_back(r);
     continue;
   }
   if(id==127){((void(__thiscall*)(P,int))0x5e6280)(ped,0);continue;}
   if(id==82||id==114||id==113||id==367){
     if(vehicle&&vehicle==r.vehicle&&at<P>(vehicle,0x460)==ped){
       int veh=fn<int(*)(P)>(1314224)(vehicle);
       if(veh<0)continue;
       if(id==113||id==367){
         if(id==113){for(int wheel=0;wheel<6;wheel++)Command(0x04fe).i(veh).i(wheel).run();}
         else Command(0x04fe).i(veh).i(r.seed%4).run();
       }else Command(id==82?0x020b:0x0a30).i(veh).run();
     }
     continue;
   }

   Vec a=pos(ped);
   // Standard SA vehicle models, excluding train cars and trailers.
   auto randomModel=[](int seed){
      int model=400+seed%212;
      while(true){switch(model){
       case 435:case 449:case 450:case 537:case 538:case 569:case 570:case 584:
       case 590:case 591:case 606:case 607:case 608:case 610:case 611:
         model=model==611?400:model+1;continue;
       default:return model;
      }}
   };
   int model=id==38?519:id==149?487:id==233?432:id==373?593:id==374?601:id==346?420:id==87?randomModel(r.seed):0;
   if(model){
      if(ped[0x2f]||!fn<bool(*)(int)>(1316592)(model)){queueFx.push_back(r);continue;}
      P mat=at<P>(ped,20);Vec dir=mat?at<Vec>(mat,16):Vec{0,1,0};
      float dist=model==519?24:12;int handle=-1;
      // Offset simultaneous spawns for people standing beside each other.
      if(role()!=0){
        float angle=(session[0x1a8]%4)*1.570796327f;
        float x=dir.x,y=dir.y;
        dir.x=x*cosf(angle)-y*sinf(angle);dir.y=x*sinf(angle)+y*cosf(angle);
      }
      Command(0x00a5).i(model).f(a.x+dir.x*dist).f(a.y+dir.y*dist).f(a.z+1).out(handle).run();
      if(handle>=0)Command(0x01c3).i(handle).run();
      ((void(*)(int))0x409c10)(model);continue;
   }

   switch(id){
    case 72:case 151:a={1544,-1353,333};break;
    case 157:a={2000,-2300,14};break;
    case 159:a.z=500;break;
    case 379:a={-2315,-1625,485};break;
    default:continue;
   }
   Command(0x04e4).f(a.x).f(a.y).run();
   if(inside)Command(0x0362).i(h).f(a.x).f(a.y).f(a.z).run();
   if(ped[0x2f]){Command(0x04bb).i(0).run();Command(0x0860).i(h).i(0).run();}
   Command(0x03cb).f(a.x).f(a.y).f(a.z).run();
   Command(0x00a1).i(h).f(a.x).f(a.y).f(a.z).run();
 }
}



