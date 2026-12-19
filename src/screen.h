#include "deps/dx.cpp"
static bool pending,started;
namespace ui=ImGui;
#ifdef CHAOS_TEST
static IDirect3DDevice9* testDevice;
#endif
bool screen(lua_State*l,bool menu=false){ if(started)return true;
#ifdef CHAOS_TEST
 auto dev=testDevice;
#else
 auto dev=*(IDirect3DDevice9**)0xC97C28;
#endif
 if(!dev)return 0;
 if(!ui::GetCurrentContext()){
   ui::CreateContext();
   auto& io=ui::GetIO();io.IniFilename=nullptr;io.LogFilename=nullptr;
   io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeuib.ttf",16,nullptr,io.Fonts->GetGlyphRangesCyrillic());
   ui::StyleColorsDark();
   auto& s=ui::GetStyle();s.WindowRounding=6;s.FramePadding={4,2};s.ItemSpacing={6,4};
   s.Colors[ImGuiCol_WindowBg]={.055f,.055f,.065f,.94f};
   s.Colors[ImGuiCol_TitleBg]=s.Colors[ImGuiCol_TitleBgActive]={.15f,.29f,.47f,1};
   ImGui_ImplDX9_Init(dev);
 }
 auto& io=ui::GetIO();
 D3DVIEWPORT9 vp{}; if(FAILED(dev->GetViewport(&vp)))return 0;
 io.DisplaySize={(float)vp.Width,(float)vp.Height};
 io.MouseDrawCursor=menu; if(menu){
 io.AddMousePosEvent(lua_tonumber(l,1),lua_tonumber(l,2));
 io.AddMouseButtonEvent(0,lua_toboolean(l,3)||lua_toboolean(l,4));
 } else {io.AddMouseButtonEvent(0,false);io.AddMousePosEvent(-100,-100);} ImGui_ImplDX9_NewFrame();ui::NewFrame();
 started=pending=true;return true;
}
static std::string keyName(int k){
 if(k>=VK_F1&&k<=VK_F12)return "F"+std::to_string(k-VK_F1+1);
 if(k>=VK_NUMPAD0&&k<=VK_NUMPAD9)return "Num "+std::to_string(k-VK_NUMPAD0);
 switch(k){
 case VK_HOME:return "Home";case VK_END:return "End";case VK_INSERT:return "Insert";
 case VK_DELETE:return "Delete";case VK_NEXT:return "Page Down";case VK_PRIOR:return "Page Up";
 case VK_PAUSE:return "Pause";case VK_SCROLL:return "Scroll Lock";case VK_OEM_3:return "~";
 default:return std::string(1,(char)k);
 }
}
int panel(lua_State*l){
 if(!screen(l,true))return 0;
 auto& io=ui::GetIO();
 int role=lua_tointeger(l,5),dur=lua_tointeger(l,6),interval=lua_tointeger(l,7);
 bool enabled=lua_toboolean(l,8),hud=lua_toboolean(l,9),guest=role==2;
 int cmd=0,toggle=0;
 ui::SetNextWindowPos({io.DisplaySize.x*.5f,io.DisplaySize.y*.5f},ImGuiCond_Once,{.5f,.5f});
 ui::SetNextWindowSize({438,450});
 bool open=true;
 int hot=luaL_optinteger(l,12,VK_F10);if(!validKey(hot))hot=VK_F10;
 std::string title="CoopChaos   /   "+keyName(hot)+"###CoopChaos";
 ui::Begin(title.c_str(),&open,ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoCollapse);
 ui::TextColored({.48f,.77f,1,1},"%s",lua_tostring(l,10));
 ui::SameLine(330);ui::Checkbox("Панель",&hud);
 ui::Separator();
 ui::AlignTextToFramePadding();ui::TextUnformatted("Клавіша меню");
 ui::SameLine(130);ui::SetNextItemWidth(145);
 if(ui::BeginCombo("##menuKey",keyName(hot).c_str(),ImGuiComboFlags_HeightLarge)){
   auto option=[&](int v){
     if(!validKey(v))return;
     bool sel=hot==v;
     if(ui::Selectable(keyName(v).c_str(),sel))hot=v;
     if(sel)ui::SetItemDefaultFocus();
   };
   for(int v=VK_F1;v<=VK_F12;++v)option(v);
   for(int v=1;v<256;++v)if(v<VK_F1||v>VK_F12)option(v);
   ui::EndCombo();
 }
 ui::SameLine();if(ui::Button("Скинути до F10"))hot=VK_F10;
 ui::Separator();
 ui::BeginDisabled(role<0);
 ui::Checkbox(guest?"Приймати ефекти хоста":"Увімкнути хаос",&enabled);
 ui::BeginDisabled(guest);
 ui::SameLine(208);
 if(ui::Button("Наступний"))cmd=-1;
 ui::SameLine();if(ui::Button("Очистити"))cmd=-2;
 bool personal=lua_toboolean(l,13);
 ui::Checkbox("Personal Chaos",&personal);ui::SameLine();ui::TextDisabled("Кожному свій ефект");
 auto slider=[](const char* title,int& v,int low,int high,int reset){
   ui::PushID(title);ui::SetNextItemWidth(244);ui::SliderInt(title,&v,low,high,low==0&&v==0?"ZChaos":"%d с",ImGuiSliderFlags_NoInput);
   if(base&&ui::IsItemHovered()){int d=at<int>(fn<P(*)()>(1340256)(),0x38);if(d)v=std::clamp(v+(d>0?1:-1),low,high);}
   ui::SameLine(350);if(ui::SmallButton("Скинути"))v=reset;ui::PopID();
 };
 slider("Тривалість",dur,0,120,0);slider("Інтервал",interval,5,300,30);
 ui::EndDisabled();ui::EndDisabled();
 ui::Separator();
 static int cat=0;
 if(ui::BeginTabBar("##cats")){
 const char* tabs[]={"Усі","Гравець","Авто","Світ","Екран","Керування","Режим"};
 for(int i=0;i<7;++i)if(ui::BeginTabItem(tabs[i])){cat=i;ui::EndTabItem();}
 ui::EndTabBar();}
 ui::TextDisabled(guest?"Список ефектів на цьому ПК":"Галочка додає до ротації. Назва запускає ефект.");
 ui::BeginChild("##list",{0,-27},true);
 ui::BeginDisabled(guest||role<0);
 int count=lua_rawlen(l,11);
 for(int i=1;i<=count;++i){
   lua_rawgeti(l,11,i);lua_rawgeti(l,-1,1);int group=lua_tointeger(l,-1);lua_pop(l,1);
   if(!cat||group==cat){
     ui::PushID(i);
     lua_rawgeti(l,-1,3);bool checked=lua_toboolean(l,-1);lua_pop(l,1);
     if(!guest){if(ui::Checkbox("##enable",&checked))toggle=i;ui::SameLine();}
     lua_rawgeti(l,-1,2);if(ui::Button(lua_tostring(l,-1)))cmd=i;lua_pop(l,1);
     lua_rawgeti(l,-1,4);if(lua_toboolean(l,-1)){ui::SameLine();ui::TextDisabled("разово");}else if(dur==0){lua_rawgeti(l,-2,6);ui::SameLine();ui::TextDisabled("%g с",lua_tonumber(l,-1));lua_pop(l,1);}
     lua_pop(l,1);ui::PopID();
   }
   lua_pop(l,1);
 }
 ui::EndDisabled();ui::EndChild();
 if(ui::Button("Закрити"))open=false;
 ui::SameLine();ui::TextDisabled("%d ефектів   /   SA:COOP 0.3.5",count);
 ui::End();
 lua_pushboolean(l,open);lua_pushinteger(l,dur);lua_pushinteger(l,interval);
 lua_pushboolean(l,enabled);lua_pushboolean(l,hud);lua_pushinteger(l,cmd);lua_pushinteger(l,toggle);
 lua_pushboolean(l,ui::IsAnyItemActive());lua_pushinteger(l,hot);lua_pushboolean(l,personal);return 10;
}
int overlay(lua_State*l){
 if(!screen(l))return 0;
 auto sz=ui::GetIO().DisplaySize;
 auto d=ui::GetBackgroundDrawList();
 int op=lua_tointeger(l,1);float a=lua_tonumber(l,2),b=lua_tonumber(l,3);
 if(op==0){
    float x=sz.x-282,y=sz.y*.31f+25*a;
    d->AddRectFilled({x,y},{x+262,y+23},IM_COL32(10,13,20,210),2);
    d->AddRectFilled({x,y+20},{x+262*std::clamp(b,0.f,1.f),y+23},a?IM_COL32(75,155,250,245):IM_COL32(242,172,61,255));
    d->AddText({x+6,y+2},0xffffffff,luaL_checkstring(l,4));
 }else if(op==1){
    d->AddRectFilled({0,0},sz,(unsigned)lua_tonumber(l,4));
 }else if(op==2){
    d->AddRectFilled({0,0},{sz.x*a,sz.y*b},0xff000000);
    d->AddRectFilled({sz.x*(1-a),sz.y*(1-b)},sz,0xff000000);
 }else if(op==3){
    auto s=luaL_checkstring(l,4);
    d->AddText({(sz.x-170)*a,(sz.y-30)*b},0xffffffff,s);
 }else if(op==4){
    d->AddCircleFilled({sz.x*a,sz.y*b},lua_tonumber(l,4),0xcaffffff);
 }
 return 0;
}
void renderPanel(){
 if(!pending)return;
 pending=false;
 ImGui_ImplDX9_RenderDrawData(ui::GetDrawData());
 auto bd=ImGui_ImplDX9_GetBackendData();
 if(bd->pVB){bd->pVB->Release();bd->pVB=nullptr;}
 if(bd->pIB){bd->pIB->Release();bd->pIB=nullptr;}
}







