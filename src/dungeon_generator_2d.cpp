#include <dungeon_generator_2d.h>
std::random_device rd;
std::mt19937 rng(rd());


std::vector<std::vector<int>> Generate_Dungeon(int attempts,int wallsize,int cellrows,int cellcols,int pruneno,int corridorwidth){ 
    int rows_= (cellrows*2+1);
    int cols_= (cellcols*2+1);
    std::vector<std::vector<int>> grid(rows_,std::vector<int>(cols_,1));
    int rid=create_rooms(grid,attempts,rows_,cols_);
    Walker walker;
    Cell curr={1,1};
    walker.history.push(curr);
    grid[1][1]=0;

    std::cout<< "Rooms" <<rid<<std::endl;
    bool maze_end=false;
    bool doors_end=false;
    std::vector<Cell> dead_ends;
    while (!doors_end){
        std::vector<char> dirs={'R','L','D','U'};
        if (!maze_end){
            int index=rng()%dirs.size();
            while (!move(walker,grid,dirs,index,rows_,cols_)){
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
            Ddata data=find_connectors_and_dead_ends(grid,rows_,cols_);
            std::vector<Connector> connectors=data.connectors;
            dead_ends=data.dead_ends;
            std::vector<Connector> doors=choose_doors(connectors,rid);
            add_doors_to_tilemap(grid,doors);
            doors_end=true;
            std::cout << "Connectors: " << connectors.size() << "\n";
            std::cout << "Doors: " << doors.size() << "\n";

            std::shuffle(dead_ends.begin(),dead_ends.end(),rng);
            for (int i=0;i<dead_ends.size();i+=pruneno){
                prune_dead(grid,dead_ends[i]);
            }
            
        }
    }
    
    return Modify_Grid(grid,corridorwidth,rows_,cols_);
}

std::vector<std::vector<int>> Modify_Grid(std::vector<std::vector<int>> &grid,int corridorwidth,int rows_,int cols_){
    std::unordered_map<int,Room> rooms;
    std::vector<std::vector<int>> ngrid(corridorwidth*rows_,std::vector<int>(cols_*corridorwidth,1));
    int roomcur=0;
    int cobwebcount=0;
    int bookcasecount=0;
    
    for (int i=0;i<rows_;i++){
        for(int j=0;j<cols_;j++){
            if (grid[i][j]==0){
                for(int k=0;k<corridorwidth;k++)
                {  
                    std::fill(ngrid[i*corridorwidth+k].begin()+j*corridorwidth, ngrid[i*corridorwidth+k].begin()+j*corridorwidth+corridorwidth, 0);
                }
            }
            else if (grid[i][j]==1){
                for(int k=0;k<corridorwidth;k++)
                {  
                    ngrid[i*corridorwidth+k][j*corridorwidth]=1;
                }
            }
            else if (grid[i][j]==-2){
                for(int k=0;k<corridorwidth;k++)
                {  
                    if (k==0) {
                        ngrid[i*corridorwidth+k][j*corridorwidth]=-2;
                        std::fill(ngrid[i*corridorwidth+k].begin()+j*corridorwidth+1, ngrid[i*corridorwidth+k].begin()+j*corridorwidth+corridorwidth, 2);}
                    else std::fill(ngrid[i*corridorwidth+k].begin()+j*corridorwidth, ngrid[i*corridorwidth+k].begin()+j*corridorwidth+corridorwidth, 2);
                }
            }
            else if(grid[i][j]==-1){
                for(int k=0;k<corridorwidth;k++)
                {  
                    std::fill(ngrid[i*corridorwidth+k].begin()+j*corridorwidth, ngrid[i*corridorwidth+k].begin()+j*corridorwidth+corridorwidth, -1);
                }
            }
            else {
                int cw = corridorwidth;
                int mid = cw / 2; 

                // Check if this specific macro-tile is directly touching a door (-1 or -2)
                bool nearDoor = (grid[i-1][j] == -1 || grid[i+1][j] == -1 || 
                                grid[i][j-1] == -1 || grid[i][j+1] == -1 ||
                                grid[i-1][j] == -2 || grid[i+1][j] == -2 || 
                                grid[i][j-1] == -2 || grid[i][j+1] == -2);

                // Check walls surrounding this specific macro-tile
                bool topWall   = (grid[i-1][j] == 1);
                bool botWall   = (grid[i+1][j] == 1);
                bool leftWall  = (grid[i][j-1] == 1);
                bool rightWall = (grid[i][j+1] == 1);
                
                // Is this a corner macro-tile?
                bool isCornerCell = (topWall || botWall) && (leftWall || rightWall);
                
                // Is this a completely empty interior tile?
                bool isInteriorCell = !topWall && !botWall && !leftWall && !rightWall;

                for(int k=0; k<cw; k++) {  
                    for(int l=0; l<cw; l++){
                        if (roomcur != grid[i][j]) {
                            roomcur = grid[i][j];
                        }

                        int tile_to_place = grid[i][j]; // Default is floor

                        // ONLY place furniture if we are NOT in a door's Safe Zone
                        if (!nearDoor) {
                            
                            // 1. CRates(-4): Only in the extreme corners of Corner Cells
                            if (topWall && leftWall && k == 0 && l == 0 ) {
                                tile_to_place = -4; 
                            } 
                            else if (topWall && rightWall && k == 0 && l == cw-1) {
                                tile_to_place = -4; 
                            } 
                            else if (botWall && leftWall && k == cw-1 && l == 0) {
                                tile_to_place = -4; 
                            } 
                            else if (botWall && rightWall && k == cw-1 && l == cw-1) {
                                tile_to_place = -4; 
                            }

                            // 2. BOOKCASES (-3): Spaced out using a Checkerboard pattern
                            else if (!isCornerCell && (i + j) % 2 == 0 && rooms[roomcur].fcount1 < 4) {
                                if (topWall && k == 0 && l == mid) {
                                    tile_to_place = -3;
                                    rooms[roomcur].fcount1++;
                                } 
                                else if (botWall && k == cw-1 && l == mid) {
                                    tile_to_place = -3;
                                    rooms[roomcur].fcount1++;
                                } 
                                else if (leftWall && l == 0 && k == mid) {
                                    tile_to_place = -3;
                                    rooms[roomcur].fcount1++;
                                } 
                                else if (rightWall && l == cw-1 && k == mid) {
                                    tile_to_place = -3;
                                    rooms[roomcur].fcount1++;
                                }
                            }

                            // 3. TABLES (-5): strictly limited to the center of interior cells
                            else if (isInteriorCell && k == mid && l == mid && rooms[roomcur].fcount3 < 1) {
                                tile_to_place = -5;
                                rooms[roomcur].fcount3++;
                            }
                        }

                        // Apply the chosen tile
                        ngrid[i*cw + k][j*cw + l] = tile_to_place;
                    }
                }
            }
        }
    }

        return ngrid;
    }








bool move(Walker &walker,std::vector<std::vector<int>> &grid,std::vector<char> &posdirs,int index,int rows_,int cols_){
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
int create_rooms(std::vector<std::vector<int>> &grid,int attempts,int rows_,int cols_){

    int rid=2;
    for (int k=0;k<attempts;k++){
        int rwidth=3+2*(rng()%2);
        int rheight=3+2*(rng()%2);
        int rstart = 3 + 2*(rng() % ((rows_ - rheight - 3)/2));
        int cstart = 3 + 2*(rng() % ((cols_ - rwidth - 3)/2));   


        bool rcreated=false;
        bool valid=true;
        bool treasure=false;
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
                    if(!treasure && rng()%3==1){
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


Ddata find_connectors_and_dead_ends(std::vector<std::vector<int>> &grid,int rows_,int cols_){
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
                    if (temp.region1!=temp.region2 && temp.region1!=1 && temp.region2!=1 && temp.region1!=-2 && temp.region2!=-2) connectors.push_back(temp);
                }
                if (grid[i][j]==0){
                    std::vector<Cell> neighbours=find_neighbours(grid,i,j);
                    int wallcount=0; //any obstacle
                    Cell dead_end={i,j,true,0};
                    for(int k=0;k<neighbours.size();k++){
                        if (neighbours[k].type!=0) wallcount+=1;
                    }
                    if (wallcount==3 && (dead_end.row!=1 || dead_end.col!=1)) dead_ends.push_back(dead_end);
                }
            }
        }
    Ddata data={connectors,dead_ends};
    return data;
}
void prune_dead(std::vector<std::vector<int>> &grid,Cell dead){

    std::vector<Cell> neighbours=find_neighbours(grid,dead.row,dead.col);
    int wallcount=0;
    Cell space;
    for(Cell neigh:neighbours){
        if (neigh.type==1) wallcount+=1;
        else space={neigh.row,neigh.col,true,0};
    }
    if (wallcount==3){
        grid[dead.row][dead.col]=1;
        
        prune_dead(grid,space);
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

void reinitialise_variables(std::vector<std::vector<int>> &grid,int &rid,Walker &walker,bool &maze_end,bool &doors_end,std::vector<Cell> &dead_ends,int rows_,int cols_,int attempts){
    std::vector<std::vector<int>> ngrid(rows_,std::vector<int>(cols_,1));
    std::vector<Cell> ndead_ends;
    rid=create_rooms(ngrid,attempts,rows_,cols_);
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