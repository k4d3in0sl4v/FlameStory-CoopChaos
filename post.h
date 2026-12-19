#include <d3dcompiler.h>
namespace post {
// Lua supplies the effect mode and clock. One draw per pass, before the menus.
static const char* src=R"HLSL(
sampler2D img : register(s0);
float4 options : register(c0);
float3 shift(float3 rgb,float amount){
 float top=max(rgb.r,max(rgb.g,rgb.b)),low=min(rgb.r,min(rgb.g,rgb.b));
 float range=top-low;
 float hue=(rgb.r==top?rgb.g-rgb.b:rgb.g==top?rgb.b-rgb.r:rgb.r-rgb.g)/max(range,0.00001);
 hue+=(rgb.r==top?0:rgb.g==top?2:4);
 float3 waves=abs(frac((hue+float3(0,4,2))/6+amount)*6-3);
 return low+range*saturate(waves-1);
}
float4 main(float2 at:TEXCOORD0):COLOR0 {
 float mode=options.x,t=options.y,r=options.z;
 float2 uv=at;
 if(mode==1)uv.x=1-at.x;
 if(mode==2)uv.x*=2;
 if(mode==3)uv.x=min(at.x,1-at.x);
 if(mode==4)uv.y=max(at.y,1-at.y);
 if(mode==5){
   uv.x+=.05*sin(.5*t+4*uv.y);
   uv.y+=.05*sin(.5*t+4*uv.x);
   uv=.5+(uv-.5)*(7./9.);
 }
 if(mode==6)uv.x+=t/2;
 if(mode==7)uv.y+=t/2;
 if(mode==8)uv.x+=.5*at.y*at.y+.05*t;
 if(mode==9)uv=clamp(floor(uv*r)/r,.001,.999);
 if(mode==10)uv*=5;
 if(mode==11)uv=1-at;
 if(mode==12)uv.y=1-at.y;
 if(mode==13)uv=.5+(at-.5)*.35;
 float3 c=tex2D(img,frac(uv)).rgb;
 float value=sqrt(dot(c*c,float3(.299,.587,.114)));
 if(mode==14)c=shift(c,-t*33/360);
 if(mode==15)c=shift(c,-.5);
 if(mode==16)c=value;
 if(mode==17)c=value+r*(c-value);
 if(mode==18)c=frac(value+r*(c-value));
 if(mode==19)c=1-c;
 if(mode==20)c=float3(0,c.g,0);
 if(mode==21)c=float3(c.r,r==2?c.g:0,r==1?c.b:0);
 return float4(c,1);
}
)HLSL";
static IDirect3DPixelShader9* ps=nullptr;
static IDirect3DDevice9* last=nullptr;
static bool init(IDirect3DDevice9* dev){
 if(last==dev)return ps!=nullptr;
 if(ps){ps->Release();ps=nullptr;}
 last=dev;
 auto lib=LoadLibraryExW(L"d3dcompiler_47.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
 if(!lib)return false;
 auto compile=(decltype(&D3DCompile))GetProcAddress(lib,"D3DCompile");
 ID3DBlob *code=nullptr,*diagnostics=nullptr;
 if(compile&&SUCCEEDED(compile(src,strlen(src),nullptr,nullptr,nullptr,"main","ps_3_0",D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&code,&diagnostics)))
   dev->CreatePixelShader((DWORD*)code->GetBufferPointer(),&ps);
 if(diagnostics){if(!code)report((const char*)diagnostics->GetBufferPointer());diagnostics->Release();}
 if(code)code->Release();
 FreeLibrary(lib);return ps!=nullptr;
}
// Emulate the visible stall without sleeping on the SA:COOP game thread.
// Keep only system-memory pixels between frames, so device resets remain possible.
static IDirect3DSurface9* still=nullptr;
static int lastSample=-1;
static bool usedStill=false;
static void clearStill(){
 if(still)still->Release();
 still=nullptr;lastSample=-1;
}
static void endFrame(){if(!usedStill)clearStill();usedStill=false;}
static bool freeze(IDirect3DDevice9* dev,IDirect3DSurface9* dst,D3DSURFACE_DESC info,int sample){
 usedStill=true;
 D3DSURFACE_DESC old{};
 if(still&&(FAILED(still->GetDesc(&old))||old.Width!=info.Width||old.Height!=info.Height||old.Format!=info.Format))clearStill();
 if(!still&&FAILED(dev->CreateOffscreenPlainSurface(info.Width,info.Height,info.Format,D3DPOOL_SYSTEMMEM,&still,nullptr)))return false;
 if(lastSample!=sample){
    if(FAILED(dev->GetRenderTargetData(dst,still)))return false;
    lastSample=sample;return true;
 }
 return SUCCEEDED(dev->UpdateSurface(still,nullptr,dst,nullptr));
}
struct Vertex{float x,y,z,w,u,v;};
static bool apply(IDirect3DDevice9* dev,int mode,float t,float param){
 if(!dev||!init(dev))return false;
 IDirect3DSurface9 *rt=nullptr,*copy=nullptr;
 IDirect3DTexture9 *tex=nullptr;
 IDirect3DStateBlock9 *state=nullptr;
 D3DSURFACE_DESC info{};
 bool ok=false;
 do{
   if(FAILED(dev->GetRenderTarget(0,&rt))||FAILED(rt->GetDesc(&info)))break;
   if(FAILED(dev->CreateTexture(info.Width,info.Height,1,D3DUSAGE_RENDERTARGET,info.Format,D3DPOOL_DEFAULT,&tex,nullptr)))break;
   if(FAILED(tex->GetSurfaceLevel(0,&copy))||FAILED(dev->StretchRect(rt,nullptr,copy,nullptr,D3DTEXF_NONE)))break;
   if(mode==22&&!freeze(dev,copy,info,int(param)))break;
   if(FAILED(dev->CreateStateBlock(D3DSBT_ALL,&state))||FAILED(state->Capture()))break;
   float x=info.Width-.5f,y=info.Height-.5f;
   Vertex v[]={{-.5f,-.5f,0,1,0,0},{x,-.5f,0,1,1,0},{-.5f,y,0,1,0,1},{x,y,0,1,1,1}};
   D3DVIEWPORT9 vp{0,0,info.Width,info.Height,0,1};
   dev->SetViewport(&vp);dev->SetVertexShader(nullptr);
   dev->SetFVF(D3DFVF_XYZRHW|D3DFVF_TEX1);
   dev->SetPixelShader(ps);
   float c[]={float(mode),t,param,0};dev->SetPixelShaderConstantF(0,c,1);
   for(auto s:{D3DRS_ZENABLE,D3DRS_ZWRITEENABLE,D3DRS_FOGENABLE,D3DRS_ALPHABLENDENABLE,D3DRS_ALPHATESTENABLE,D3DRS_STENCILENABLE,D3DRS_SCISSORTESTENABLE,D3DRS_SRGBWRITEENABLE})dev->SetRenderState(s,FALSE);
   dev->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
   dev->SetRenderState(D3DRS_COLORWRITEENABLE,15);
   dev->SetTexture(0,tex);
   dev->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);
   dev->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);
   dev->SetSamplerState(0,D3DSAMP_SRGBTEXTURE,0);
   ok=SUCCEEDED(dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,v,sizeof(Vertex)));
   state->Apply();
 }while(false);
 if(state)state->Release();if(copy)copy->Release();if(tex)tex->Release();if(rt)rt->Release();
 return ok;
}
static int filter(lua_State*l){
 bool ok=apply(*(IDirect3DDevice9**)0xC97C28,luaL_checkinteger(l,1),luaL_checknumber(l,2),luaL_optnumber(l,3,0));
 lua_pushboolean(l,ok);return 1;
}
}


