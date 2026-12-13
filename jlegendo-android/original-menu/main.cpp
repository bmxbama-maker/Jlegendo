// C++17, GCC, SDL2 >= 2.0.18, Linux. Standalone viewer for MagicPro.
#include <cmath>
#include "menu.hpp"
#include <SDL.h>
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"
#include "layout.inc"
#include <memory>
#include <stdexcept>
#include <cstring>
#include <cstdio>

struct Session {
    bool platform=false, backend=false;
    ~Session() {
        if(backend) ImGui_ImplSDLRenderer2_Shutdown();
        if(platform) ImGui_ImplSDL2_Shutdown();
        if(ImGui::GetCurrentContext()) ImGui::DestroyContext();
    }
};
void capture(SDL_Renderer *r, int frame) {
    char name[32]; std::snprintf(name,sizeof name,"view-%d.bmp",frame);
    std::unique_ptr<SDL_Surface,decltype(&SDL_FreeSurface)> s(
        SDL_CreateRGBSurfaceWithFormat(0,1120,680,32,SDL_PIXELFORMAT_ARGB8888),SDL_FreeSurface);
    if(!s || SDL_RenderReadPixels(r,nullptr,s->format->format,s->pixels,s->pitch) ||
        SDL_SaveBMP(s.get(),name)) throw std::runtime_error(SDL_GetError());
}
int main(int argc,char **argv) try {
    bool test=argc>1 && !std::strcmp(argv[1],"--test");
    struct Quit { ~Quit(){SDL_Quit();} } quit;
    if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_TIMER)) throw std::runtime_error(SDL_GetError());
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"linear");
    std::unique_ptr<SDL_Window,decltype(&SDL_DestroyWindow)> win(
        SDL_CreateWindow("Magic | Native UI",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
                         1120,680,test?SDL_WINDOW_HIDDEN:SDL_WINDOW_SHOWN),SDL_DestroyWindow);
    if(!win) throw std::runtime_error(SDL_GetError());
    std::unique_ptr<SDL_Renderer,decltype(&SDL_DestroyRenderer)> renderer(
        SDL_CreateRenderer(win.get(),-1,test?SDL_RENDERER_SOFTWARE:0),SDL_DestroyRenderer);
    auto r=renderer.get();
    if(!r) throw std::runtime_error(SDL_GetError());
    Session session;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    auto &io=ImGui::GetIO();
    io.IniFilename=nullptr;
    MagicMenu ui;
    if(!test){
        std::FILE* f=std::fopen("magic-ui.txt","r");
        if(f){
            int lang=2;auto values=ui.data;
            bool valid=std::fscanf(f,"%d",&lang)==1 && lang>=0 && lang<3;
            for(float& value:values)valid=valid && std::fscanf(f,"%f",&value)==1 && std::isfinite(value) && value>=-1 && value<=200;
            if(valid){ui.language=lang;ui.data=values;}
            std::fclose(f);
        }
    }
    ImFontGlyphRangesBuilder builder;
    builder.AddRanges(io.Fonts->GetGlyphRangesCyrillic());
    for(const auto& row:label)for(auto text:row) builder.AddText(text);
    builder.AddText(languages[0]);
    ImVector<ImWchar> ranges;
    builder.BuildRanges(&ranges);
    ui.font=io.Fonts->AddFontFromFileTTF("assets/PingFang.otf",26.f,nullptr,ranges.Data);
    if(!ui.font) throw std::runtime_error("PingFang");
    session.platform=ImGui_ImplSDL2_InitForSDLRenderer(win.get(),r);
    if(!session.platform) throw std::runtime_error("SDL platform");
    session.backend=ImGui_ImplSDLRenderer2_Init(r);
    if(!session.backend) throw std::runtime_error("SDL renderer");
    for(int frame=0; ;++frame){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            ImGui_ImplSDL2_ProcessEvent(&e);
            if(e.type==SDL_QUIT) return 0;
            if(e.type==SDL_KEYDOWN && !e.key.repeat){
                if(e.key.keysym.sym==SDLK_ESCAPE) return 0;
                if(e.key.keysym.sym>=SDLK_1 && e.key.keysym.sym<=SDLK_5) ui.tab=e.key.keysym.sym-SDLK_1;
            }
        }
        if(test){
            int page=frame/3;
            ui.tab=page<5?page:page==5?1:0;
            ui.language=page==6?1:page==7?0:2;
            ui.data[39]=page==5;
            ui.data[5]=ui.data[7]=ui.data[12]=1;
            ui.anim=ui.data;
        }
        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        ui.draw();
        if(ui.requestSave){
            std::FILE* f=std::fopen("magic-ui.txt","w");
            if(f){
                bool ok=std::fprintf(f,"%d\n",ui.language)>0;
                for(float value:ui.data)ok=(std::fprintf(f,"%.8g\n",value)>0)&&ok;
                if(std::fclose(f)==0 && ok)ui.savedUntil=ImGui::GetTime()+2;
            }
        }
        ImGui::Render();
        SDL_SetRenderDrawColor(r,42,38,53,255);
        SDL_RenderClear(r);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(),r);
        if(test && frame%3==2) capture(r,frame/3);
        SDL_RenderPresent(r);
        if(test && frame==23) break;
        if(!test) SDL_Delay(12);
    }
    return 0;
} catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}
