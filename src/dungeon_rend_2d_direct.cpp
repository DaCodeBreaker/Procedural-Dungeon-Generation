#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <vector>
#include <iostream>
#include <random>
#include <stack>
#include <algorithm>
#include <dungeon_generator_2d.h>
#define WIDTH 800
#define HEIGHT 600




int corridorwidth=2;
int attempts=100;
int wallsize= 5;
int cellrows= 20;
int cellcols=20;
int pruneno=2;
int uiattempts=100;
int uiwallsize= 5;
int uicellrows= 20;
int uicellcols=20;
int uipruneno=2;

const char* pruneOptions[] = {

    "25%",
    "33%",
    "50%",
    "100%"
};

void draw_tilemap(SDL_Renderer *renderer,std::vector<std::vector<int>> &grid);


int main(){
    
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window=SDL_CreateWindow("dungeontest",WIDTH,HEIGHT,0);
    SDL_Renderer *renderer=SDL_CreateRenderer(window,nullptr);
    
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io=ImGui::GetIO();
    ImGui::StyleColorsDark();    
    ImGui_ImplSDL3_InitForSDLRenderer(window,renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
    
    
    
    
    
    
    bool running=true;
    SDL_Event event;

    std::vector<std::vector<int>> grid =
    Generate_Dungeon(attempts, wallsize, cellrows, cellcols, pruneno, corridorwidth);

while (running)
{
    while (SDL_PollEvent(&event))
    {
        ImGui_ImplSDL3_ProcessEvent(&event);

        if (event.type == SDL_EVENT_QUIT)
            running = false;
    }

    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowSize(ImVec2(100,300), ImGuiCond_Once);

    ImGui::Begin("Dungeon");

    ImGui::Text("Tester");

    ImGui::SliderInt("Attempts",&uiattempts,1,1000);
    ImGui::SliderInt("Cell Rows",&uicellrows,1,200);
    ImGui::SliderInt("Cell Columns",&uicellcols,1,200);
    ImGui::SliderInt("Wallsize",&uiwallsize,1,100);
    ImGui::Combo("Prune %",
                 &uipruneno,
                 pruneOptions,
                 IM_ARRAYSIZE(pruneOptions));

    if(ImGui::Button("Regenerate Maze"))
    {
        attempts = uiattempts;
        cellrows = uicellrows;
        cellcols = uicellcols;
        wallsize = uiwallsize;

        switch(uipruneno)
        {
            case 0: pruneno = 4; break;
            case 1: pruneno = 3; break;
            case 2: pruneno = 2; break;
            case 3: pruneno = 1; break;
        }

        grid = Generate_Dungeon(
            attempts,
            wallsize,
            cellrows,
            cellcols,
            pruneno,corridorwidth
        );
    }

    ImGui::End();

    SDL_SetRenderDrawColor(renderer,0,0,0,255);
    SDL_RenderClear(renderer);

    draw_tilemap(renderer, grid);

    ImGui::Render();

    ImGui_ImplSDLRenderer3_RenderDrawData(
        ImGui::GetDrawData(),
        renderer
    );

    SDL_RenderPresent(renderer);
}
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();


    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}






void draw_tilemap(SDL_Renderer *renderer,std::vector<std::vector<int>> &grid){
    int rows_=grid.size();
    int cols_=grid[0].size();
    for (int i=0;i<rows_;i++){
            for (int j=0;j<cols_;j++){
                float offsetx=(WIDTH-cols_*wallsize)/2+(float)j*wallsize;
                float offsety=(HEIGHT-rows_*wallsize)/2+(float)i*wallsize;
            
                if (grid[i][j]==0)
                {
                    SDL_SetRenderDrawColor(renderer,255,255,255,255); 
                    
                    SDL_FRect temprect={offsetx,offsety,(float)wallsize,(float)wallsize};
                    SDL_RenderFillRect(renderer,&(temprect));
                }
                else if (grid[i][j]==1)
                {
                    SDL_SetRenderDrawColor(renderer,255,0,0,255); 
                    SDL_FRect temprect={offsetx,offsety,(float)wallsize,(float)wallsize};
                    SDL_RenderFillRect(renderer,&(temprect));
                    
                }
                else if (grid[i][j]==-1)
                {
                    SDL_SetRenderDrawColor(renderer,0,0,255,255); 
                    SDL_FRect temprect={offsetx,offsety,(float)wallsize,(float)wallsize};
                    SDL_RenderFillRect(renderer,&(temprect));
                    
                }
                else if (grid[i][j]==-2)
                {
                    SDL_SetRenderDrawColor(renderer,255,0,255,255); 
                    SDL_FRect temprect={offsetx,offsety,(float)wallsize,(float)wallsize};
                    SDL_RenderFillRect(renderer,&(temprect));
                    
                }
                else if (grid[i][j]==-3)
                {
                    SDL_SetRenderDrawColor(renderer,255,255,0,255); 
                    SDL_FRect temprect={offsetx,offsety,(float)wallsize,(float)wallsize};
                    SDL_RenderFillRect(renderer,&(temprect));
                    
                }
                else if (grid[i][j]==-4)
                {
                    SDL_SetRenderDrawColor(renderer,150,100,50,255); 
                    SDL_FRect temprect={offsetx,offsety,(float)wallsize,(float)wallsize};
                    SDL_RenderFillRect(renderer,&(temprect));
                    
                }
                else if (grid[i][j]==-5)
                {
                    SDL_SetRenderDrawColor(renderer,200,150,150,255); 
                    SDL_FRect temprect={offsetx,offsety,(float)wallsize,(float)wallsize};
                    SDL_RenderFillRect(renderer,&(temprect));
                    
                }
                else{
                    SDL_SetRenderDrawColor(renderer,0,255,0,255); 
                    
                    SDL_FRect temprect={offsetx,offsety,(float)wallsize,(float)wallsize};
                    SDL_RenderFillRect(renderer,&(temprect));
                }
            }
        }
}
