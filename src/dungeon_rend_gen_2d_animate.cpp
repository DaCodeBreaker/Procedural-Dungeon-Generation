#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <vector>
#include <iostream>
#include <random>
#include <stack>
#include <algorithm>
#define WIDTH 800
#define HEIGHT 600
#define rows_ (cellrows*2+1)
#define cols_ (cellcols*2+1)


struct Cell{
    int row;
    int col;
    bool visited=false;
    int type=0;

};

struct Walker{
    int row=1;
    int col=1;
    std::stack<Cell> history;
};

struct Connector{
    int row;
    int col;
    int region1;
    int region2;
};
struct Ddata{
    std::vector <Connector> connectors;
    std::vector <Cell> dead_ends;
};

std::random_device rd;
std::mt19937 rng(rd());

int attempts=100;
int wallsize= 5;
int cellrows= 40;
int cellcols=40;
int pruneno=2;
int uiattempts=100;
int uiwallsize= 5;
int uicellrows= 40;
int uicellcols=40;
int uipruneno=2;
const char* pruneOptions[] = {

    "25%",
    "33%",
    "50%",
    "100%"
};
void reinitialise_variables(std::vector<std::vector<int>> &grid,int &rid,Walker &walker,bool &maze_end,bool &doors_end,std::vector<Cell> &dead_ends);
void prune_dead(std::vector<std::vector<int>> &grid,Cell dead,SDL_Renderer *renderer);
std::vector<Cell> find_neighbours(std::vector<std::vector<int>> &grid,int i,int j);
bool move(Walker &walker,std::vector<std::vector<int>> &grid,std::vector<char> &posdirs,int index);
int create_rooms(std::vector<std::vector<int>> &grid);
void draw_tilemap(SDL_Renderer *renderer,std::vector<std::vector<int>> &grid);
void unionsize(int r1,int r2,std::vector<int> &parents,std::vector<int> &size);
std::vector<Connector> choose_doors(std::vector<Connector> &connectors,int rno);
int finduparent(int r1,std::vector<int> &parents);
void add_doors_to_tilemap(std::vector<std::vector<int>> &grid,std::vector<Connector> doors);
Ddata find_connectors_and_dead_ends(std::vector<std::vector<int>> &grid);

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


    std::vector<std::vector<int>> grid(rows_,std::vector<int>(cols_,1));
    int rid=create_rooms(grid);
    Walker walker;
    Cell curr={1,1};
    walker.history.push(curr);
    grid[1][1]=0;
    
    std::cout<< "Rooms" <<rid<<std::endl;
    bool maze_end=false;
    bool doors_end=false;
    std::vector<Cell> dead_ends;
    while (running){
        std::vector<char> dirs={'R','L','D','U'};

        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
        
        ImGui::SetNextWindowSize(ImVec2(100, 300), ImGuiCond_Once);
        ImGui::Begin("Dungeon");
        ImGui::Text("Tester");

        ImGui::SliderInt("Attempts", &uiattempts, 1, 1000);
        ImGui::SliderInt("Cell Rows", &uicellrows, 1, 200);
        ImGui::SliderInt("Cell Columns", &uicellcols, 1, 200);
        ImGui::SliderInt("Wallsize", &uiwallsize, 1, 100);
        ImGui::Combo("Prune %",&uipruneno,pruneOptions,IM_ARRAYSIZE(pruneOptions));

        if (ImGui::Button("Regenerate Maze"))
        {
            attempts=uiattempts;
            cellrows=uicellrows;
            cellcols=uicellcols;
            wallsize=uiwallsize;
            switch(uipruneno)
            {
                case 0: pruneno = 4; break;
                case 1: pruneno = 3; break;
                case 2: pruneno = 2; break;
                case 3: pruneno = 1; break;
            }
            reinitialise_variables(grid,rid,walker,maze_end,doors_end,dead_ends);
        }


        ImGui::End();


        
        

        
        SDL_SetRenderDrawColor(renderer,0,0,0,255);
        SDL_RenderClear(renderer);
        draw_tilemap(renderer,grid);
        

        if (!maze_end){
            int index=rng()%dirs.size();
            while (!move(walker,grid,dirs,index)){
                if (dirs.empty()){
                    if (!walker.history.empty()) {
                        Cell prev=walker.history.top();
                        walker.row=prev.row;
                        walker.col=prev.col;
                        walker.history.pop();
                        dirs={'R','L','D','U'};
                    }
                    else{
                        maze_end=true;
                        break;
                    }
                }
                index=rng()%dirs.size();   
            }
        }

        if (maze_end && !doors_end){
            Ddata data=find_connectors_and_dead_ends(grid);
            std::vector<Connector> connectors=data.connectors;
            dead_ends=data.dead_ends;
            std::vector<Connector> doors=choose_doors(connectors,rid);
            add_doors_to_tilemap(grid,doors);
            doors_end=true;
            std::cout << "Connectors: " << connectors.size() << "\n";
            std::cout << "Doors: " << doors.size() << "\n";

            std::shuffle(dead_ends.begin(),dead_ends.end(),rng);
            for (int i=0;i<dead_ends.size();i+=pruneno){
                prune_dead(grid,dead_ends[i],renderer);
            }
            
        }
        
        
        
        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(
            ImGui::GetDrawData(),
            renderer
        );
        SDL_RenderPresent(renderer);


        while (SDL_PollEvent(&event)){
            if (event.type==SDL_EVENT_QUIT){
                running=false;
            }
            ImGui_ImplSDL3_ProcessEvent(&event);
        }
        SDL_Delay(1);

    }

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();


    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}




bool move(Walker &walker,std::vector<std::vector<int>> &grid,std::vector<char> &posdirs,int index){
    char dir=posdirs[index];
    if (dir=='R'  && walker.col+2<cols_-1){
        if (grid[walker.row][walker.col+2]!=1){
            posdirs.erase(posdirs.begin()+index);
            return false;
        }
        else{
            Cell tempcell={walker.row,walker.col};
            walker.history.push(tempcell);
            grid[walker.row][walker.col+1]=0;
            grid[walker.row][walker.col+2]=0;
            walker.col+=2;
            
            return true;
        }
    }
    
    
    if (dir=='L'  && walker.col-2>0){
        if (grid[walker.row][walker.col-2]!=1){
            posdirs.erase(posdirs.begin()+index);
            return false;
        }
        else{
            Cell tempcell={walker.row,walker.col};
            walker.history.push(tempcell);
            grid[walker.row][walker.col-1]=0;
            grid[walker.row][walker.col-2]=0;
            walker.col-=2;
            
            return true;
        }
    }

    if (dir=='D'  && walker.row+2<rows_-1){
        if (grid[walker.row+2][walker.col]!=1){
            posdirs.erase(posdirs.begin()+index);
            return false;
            
        }
        else{
            Cell tempcell={walker.row,walker.col};
            walker.history.push(tempcell);
            grid[walker.row+1][walker.col]=0;
            grid[walker.row+2][walker.col]=0;
            walker.row+=2;
            
            return true;
        }
    }
    if (dir=='U' && walker.row-2>0){
        if (grid[walker.row-2][walker.col]!=1){
            posdirs.erase(posdirs.begin()+index);
            return false;
        
        }
        else{
            Cell tempcell={walker.row,walker.col};
            walker.history.push(tempcell);
            grid[walker.row-1][walker.col]=0;
            grid[walker.row-2][walker.col]=0;
            walker.row-=2;
            
            return true;
        }
    }
    posdirs.erase(posdirs.begin()+index);
    return false;
}
int create_rooms(std::vector<std::vector<int>> &grid){
    int rid=2;
    for (int k=0;k<attempts;k++){
        int rwidth=7+2*(rng()%5);
        int rheight=7+2*(rng()%5);
        int rstart = 3 + 2*(rng() % ((rows_ - rheight - 3)/2));
        int cstart = 3 + 2*(rng() % ((cols_ - rwidth - 3)/2));   

        bool treasure=false;
        bool rcreated=false;
        bool valid=true;
        for (int i=rstart;i<(rstart+rheight);i++){
            for (int j=cstart;j<(cstart+rwidth);j++){
                if (grid[i][j]!=1) {
                    valid=false;
                    break;
                }
                
            }
            
            if (!valid) break;
        }
        if (valid){
            for (int i=rstart;i<(rstart+rheight);i++){
                for (int j=cstart;j<(cstart+rwidth);j++){
                    if(!treasure && rng()%5==1){
                        grid[i][j]=-2;
                        treasure=true;
                        }
                    
                    else grid[i][j]=rid;
                    
                    }   
                }
            rid+=1;
        }
    }
      return rid;  
              
}
void add_doors_to_tilemap(std::vector<std::vector<int>> &grid,std::vector<Connector> doors){
    for (Connector door:doors){
        grid[door.row][door.col]=-1;
    }
}

void draw_tilemap(SDL_Renderer *renderer,std::vector<std::vector<int>> &grid){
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
                else{
                    SDL_SetRenderDrawColor(renderer,0,255,0,255); 
                    
                    SDL_FRect temprect={offsetx,offsety,(float)wallsize,(float)wallsize};
                    SDL_RenderFillRect(renderer,&(temprect));
                }
            }
        }
}
Ddata find_connectors_and_dead_ends(std::vector<std::vector<int>> &grid){
    std::vector<Connector> connectors;
    std::vector<Cell> dead_ends;
    for (int i=1;i<rows_-1;i++){
            for (int j=1;j<cols_-1;j++){
                if (grid[i][j]==1){
                    Connector temp={i,j,1,1};
                    if (grid[i+1][j]!=1){
                        if (temp.region1==1) temp.region1=grid[i+1][j];
                        else temp.region2=grid[i+1][j];
                    }
                    if (grid[i-1][j]!=1){
                        if (temp.region1==1) temp.region1=grid[i-1][j];
                        else temp.region2=grid[i-1][j];
                    }
                    if (grid[i][j+1]!=1){
                        if (temp.region1==1) temp.region1=grid[i][j+1];
                        else temp.region2=grid[i][j+1];
                    }
                    if (grid[i][j-1]!=1){
                        if (temp.region1==1) temp.region1=grid[i][j-1];
                        else temp.region2=grid[i][j-1];
                    }
                    if (temp.region1!=temp.region2 && temp.region1!=1 && temp.region2!=1 && temp.region1!=-2 && temp.region2!=-2 ) connectors.push_back(temp);
                }
                if (grid[i][j]==0){
                    std::vector<Cell> neighbours=find_neighbours(grid,i,j);
                    int wallcount=0; //any obstacle
                    Cell dead_end={i,j,true,0};
                    for(int k=0;k<neighbours.size();k++){
                        if (neighbours[k].type!=0) wallcount+=1;
                    }
                    if (wallcount==3) dead_ends.push_back(dead_end);
                }
            }
        }
    Ddata data={connectors,dead_ends};
    return data;
}
void prune_dead(std::vector<std::vector<int>> &grid,Cell dead,SDL_Renderer *renderer){

    std::vector<Cell> neighbours=find_neighbours(grid,dead.row,dead.col);
    int wallcount=0;
    Cell space;
    for(Cell neigh:neighbours){
        if (neigh.type==1) wallcount+=1;
        else space={neigh.row,neigh.col,true,0};
    }
    if (wallcount==3){
        grid[dead.row][dead.col]=1;
        draw_tilemap(renderer,grid);
        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(
            ImGui::GetDrawData(),
            renderer
        );
        SDL_RenderPresent(renderer);
        SDL_Delay(5);
        prune_dead(grid,space,renderer);
    }
}

std::vector<Connector> choose_doors(std::vector<Connector> &connectors,int rno){
    std::shuffle(connectors.begin(),connectors.end(),rng);
    std::vector<Connector> doors;
    std::vector<int> parents(rno,1);
    std::vector<int> size(rno,1);
    for (int i=0;i<rno;i++){
        parents[i]=i;
    }
    for(Connector &potdoor:connectors){
        if (finduparent(potdoor.region1,parents)!=finduparent(potdoor.region2,parents)){
            doors.push_back(potdoor);
            unionsize(potdoor.region1,potdoor.region2,parents,size);
        }
    }
    return doors;
    

}
void unionsize(int r1,int r2,std::vector<int> &parents,std::vector<int> &size){
    int p1=finduparent(r1,parents);
    int p2=finduparent(r2,parents);
    if (size[p1]>=size[p2]){
        parents[p2]=p1;
        size[p1]+=size[p2];
    }
    else{
        parents[p1]=p2;
        size[p2]+=size[p1];
    }
}
std::vector<Cell> find_neighbours(std::vector<std::vector<int>> &grid,int i,int j){
    std::vector<Cell> neighbours;
    Cell t1={i+1,j,true,grid[i+1][j]};
    Cell t2={i-1,j,true,grid[i-1][j]};
    Cell t3={i,j+1,true,grid[i][j+1]};
    Cell t4={i,j-1,true,grid[i][j-1]};
    neighbours.push_back(t1);
    neighbours.push_back(t2);
    neighbours.push_back(t3);
    neighbours.push_back(t4);
    return neighbours;
}
int finduparent(int r1,std::vector<int> &parents){

    if (parents[r1]==r1) return r1;
    else return parents[r1]=finduparent(parents[r1],parents);
}

void reinitialise_variables(std::vector<std::vector<int>> &grid,int &rid,Walker &walker,bool &maze_end,bool &doors_end,std::vector<Cell> &dead_ends){
    std::vector<std::vector<int>> ngrid(rows_,std::vector<int>(cols_,1));
    std::vector<Cell> ndead_ends;
    rid=create_rooms(ngrid);
    Walker nwalker;
    Cell curr={1,1};
    nwalker.history.push(curr);
    ngrid[1][1]=0;
    
    std::cout<< "Rooms" <<rid<<std::endl;
    maze_end=false;
    doors_end=false;
    walker=nwalker;
    grid=ngrid;
    dead_ends=ndead_ends;
    
}