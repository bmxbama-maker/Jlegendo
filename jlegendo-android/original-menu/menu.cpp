// C++17 / Dear ImGui 1.91.9b. Magic libPUBGM.so ca3bdd0d, main menu only.
#include "menu.hpp"
#include "layout.inc"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace {
using V=ImVec2;
constexpr ImU32 ink=0xff261a1a, edge=0xffd2beb4, active=0xffe6994d;
void print(ImDrawList* d,V pos,const char* s,ImU32 color=ink,float anchor=0){
    V size=ImGui::CalcTextSize(s);
    d->AddText({pos.x-anchor*size.x,pos.y-.5f*size.y},color,s);
}
bool hit(const char *id,V p,V size){
    ImGui::SetCursorScreenPos(p);
    bool pressed=ImGui::InvisibleButton(id,size);
    if(ImGui::IsItemHovered())ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
    return pressed;
}
struct Widgets {
    MagicMenu &m;
    ImDrawList* d=ImGui::GetWindowDrawList();
    V p=ImGui::GetCursorScreenPos();
    float width=ImGui::GetContentRegionAvail().x;
    const char* tr(int id)const{return label[id][m.language];}
    bool on(int id) const{return m.data[id]!=0;}
    void advance(float h){p.y+=h+8.8f;}
    void space(){p.y+=8.8f;}
    void separator(){d->AddLine(p,{p.x+width,p.y},0x78887766);advance(1);}
    void text(int id){print(d,{p.x,p.y+13},tr(id));advance(26);}
    void hint(int id){
        auto end=ImGui::GetFont()->CalcTextSizeA(26,10000,width,tr(id));
        d->AddText(ImGui::GetFont(),26,p,0xff65626a,tr(id),nullptr,width);advance(end.y);
    }
    void toggle(int id){
        ImGui::PushID(id);
        const float h=42.8f,cy=p.y+h*.5f,x=p.x+width-55;
        if(hit("##toggle",p,{width,h}))m.data[id]=!on(id);
        float &t=m.anim[id];
        t+=(m.data[id]-t)*(1-std::exp(-14*ImGui::GetIO().DeltaTime));
        auto a=ImGui::ColorConvertU32ToFloat4(0xffd7cdc8);
        auto b=ImGui::ColorConvertU32ToFloat4(active);
        a.x+=(b.x-a.x)*t; a.y+=(b.y-a.y)*t; a.z+=(b.z-a.z)*t;
        print(d,{p.x,cy},tr(id));
        d->AddRectFilled({x,cy-15.4f},{x+55,cy+15.4f},ImGui::ColorConvertFloat4ToU32(a),15.4f);
        d->AddCircleFilled({x+15.4f+t*24.2f,cy},12.1f,0xffffffff,24);
        advance(h);ImGui::PopID();
    }
    void slider(int id,float lo,float hi,const char* fmt){
        ImGui::PushID(id);
        float &v=m.data[id];
        float x=p.x+10,end=p.x+width-10,y=p.y+36;
        hit("##track",p,{width,50});
        if(ImGui::IsItemActive())v=lo+(hi-lo)*std::clamp((ImGui::GetIO().MousePos.x-x)/(end-x),0.f,1.f);
        v=std::clamp(v,lo,hi);
        char value[64];std::snprintf(value,sizeof value,fmt,double(v));
        print(d,{p.x,p.y+13},tr(id));print(d,{p.x+width,p.y+13},value,ink,1);
        float tip=x+(end-x)*(v-lo)/(hi-lo);
        d->AddRectFilled({x,y-4},{end,y+4},0xfff5ebeb,4);
        d->AddRectFilled({x,y-4},{tip,y+4},0xffe6a666,4);
        d->AddCircleFilled({tip,y},10,0xffd98c4d,28);
        advance(50);ImGui::PopID();
    }
    void button(int id){
        float w=ImGui::CalcTextSize(tr(id)).x+17.6f;
        if(hit(tr(id),p,{w,38})){
            if(id==42)m.requestSave=true;
            if(id==16)m.requestFps=true;
        }
        ImU32 color=ImGui::IsItemActive()?0xffe6bfa6:ImGui::IsItemHovered()?0xffebd9cc:0xfff5ebeb;
        d->AddRectFilled(p,{p.x+w,p.y+38},color,8);
        d->AddRect(p,{p.x+w,p.y+38},edge,8);
        print(d,{p.x+w*.5f,p.y+19},tr(id),ink,.5f);
        advance(38);
        if(id==42 && m.savedUntil>ImGui::GetTime()) text(43);
    }
    void group(int id,const char* const* names,int n,int &selected){
        ImGui::PushID(id);
        const float w=(width-4)/n;
        d->AddRectFilled(p,{p.x+width,p.y+44},0xfff5ebeb,10);
        d->AddRect(p,{p.x+width,p.y+44},edge,10);
        for(int i=0;i<n;++i){
            V q{p.x+2+w*i,p.y+2};
            if(hit(names[i],q,{w,40}))selected=i;
            bool current=i==selected;
            if(current)d->AddRectFilled(q,{q.x+w,q.y+40},active,8);
            print(d,{q.x+w*.5f,q.y+20},names[i],current?0xffffffff:ink,.5f);
        }
        advance(44);ImGui::PopID();
    }
    void segments(int a,int b){
        const char* names[]={tr(a),tr(b)};
        int value=int(m.data[a]);group(a,names,2,value);m.data[a]=float(value);
    }
    void languages(){group(36,::languages,3,m.language);}
};
}
MagicMenu::MagicMenu(){
    data[23]=5;data[24]=10;data[31]=50;data[32]=6;data[33]=1;data[34]=10;data[40]=100;data[41]=90;
}
void MagicMenu::draw(){
    requestFps=requestSave=false;
    V screen=ImGui::GetIO().DisplaySize;
    V size{std::min(740.f,screen.x),std::min(570.f,screen.y)};
    if(!positioned){pos={(screen.x-size.x)/2,(screen.y-size.y)/2};positioned=true;}
    pos.x=std::clamp(pos.x,0.f,screen.x-size.x);pos.y=std::clamp(pos.y,0.f,screen.y-size.y);
    V p=pos;
    ImGui::SetNextWindowPos(p);ImGui::SetNextWindowSize(size);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,V{0,0});
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,V{11,8.8f});
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,27.5f);
    ImGui::PushFont(font);
    ImGui::Begin("##native_menu",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoMove|
        ImGuiWindowFlags_NoBackground|ImGuiWindowFlags_NoScrollWithMouse|ImGuiWindowFlags_NoSavedSettings);
    auto d=ImGui::GetWindowDrawList();
    V end{p.x+size.x,p.y+size.y};
    d->AddRectFilled(p,end,0xc8ffffff,27.5f);
    d->AddRect(p,end,0xa0beaaa0,27.5f,0,1.5f);
    hit("##move",p,{177,150});
    if(ImGui::IsItemActive()){V delta=ImGui::GetIO().MouseDelta;pos.x+=delta.x;pos.y+=delta.y;}
    // Native no-texture branch, no avatar URL or login required.
    V center{p.x+89.49f,p.y+82.04f};
    d->AddCircleFilled(center,62.04f,0xfff0e6e6,48);
    d->AddCircle(center,63.54f,0xffd2beb4,48,2);
    for(int i=0;i<5;i++){
        auto r=nav[i];V a{p.x+r.x,p.y+r.y},b{p.x+r.r,p.y+r.b};
        if(hit(label[i][1],a,{r.r-r.x,r.b-r.y}))tab=i;
        d->AddRectFilled(a,b,i==tab?0xdce6aa78:ImGui::IsItemHovered()?0xb4e6d2c8:0xa0f5eeeb,10);
        d->AddRect(a,b,0xa0bea596,10,0,1.2f);
        print(d,{(a.x+b.x)/2,(a.y+b.y)/2},label[i][language],0xff2d231e,.5f);
    }
    d->AddLine({p.x+180,p.y+20},{p.x+180,end.y-20},0x78beaaa0,1.5f);
    ImGui::SetCursorScreenPos({p.x+198,p.y+24});
    ImGui::PushID(tab);
    if(ImGui::BeginChild("##content",{std::max(80.f,size.x-214),std::max(80.f,size.y-40)},0,
        ImGuiWindowFlags_NoScrollbar)){
        Widgets w{*this};renderTab(w,tab);
        ImGui::SetCursorScreenPos(w.p);ImGui::Dummy({1,1});
    }
    ImGui::EndChild();ImGui::PopID();
    ImGui::End();ImGui::PopFont();ImGui::PopStyleVar(3);
}
