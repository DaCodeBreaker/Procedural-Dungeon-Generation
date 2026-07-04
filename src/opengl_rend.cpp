#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <shader.h>
#include <camera.h>
#include <model.h>
#include <mesh.h>
#include <iostream>
#include <cmath>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <dungeon_generator_2d.h>

#define WIDTH 800
#define HEIGHT 600
#define wallsize 30

int corridorwidth=3;
int cellrows=20;
int cellcols=20;
int rows_ ((cellrows*2+1)*3);
int cols_ ((cellcols*2+1)*3);
float radius=0.0f;
bool collision_check(glm::vec3 camerapos,std::vector<std::vector<int>> &grid);
int main(){
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window=SDL_CreateWindow("3ddungeontest",WIDTH,HEIGHT,SDL_WINDOW_OPENGL);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GLContext context=SDL_GL_CreateContext(window);
    
    bool running=true;
    SDL_Event event;

    if (!context)
    {
        printf("Context creation failed\n");
        return -1;
    }

    if (!gladLoadGLLoader(
            (GLADloadproc)SDL_GL_GetProcAddress))
    {
        printf("Failed to initialize GLAD\n");
        return -1;
    }

    glViewport(0,0,WIDTH,HEIGHT);


    //starts here
    Shader shaderprogram=Shader("../shaders/vpath.vs","../shaders/fpath.fs");
    //Shader lightshader=Shader("../shaders/vpath.vs","../shaders/f_lightsource.fs");



    float h=(float)wallsize/2.0f;
    float t=h*4.0f;
    float vertices[] = {
    // ================= BACK (z = 0) =================
    // Position                  UV          Normal
    0.0f, 0.0f, 0.0f,            0.0f,0.0f,  0.0f,0.0f,-1.0f,
    2*h,  0.0f, 0.0f,            0.0f,1.0f,  0.0f,0.0f,-1.0f,
    2*h,  2*h, 0.0f,             1.0f,1.0f,  0.0f,0.0f,-1.0f,

    2*h,  2*h, 0.0f,             1.0f,1.0f,  0.0f,0.0f,-1.0f,
    0.0f, 2*h, 0.0f,             1.0f,0.0f,  0.0f,0.0f,-1.0f,
    0.0f, 0.0f, 0.0f,            0.0f,0.0f,  0.0f,0.0f,-1.0f,

    // ================= FRONT (z = 2*t) =================
    0.0f, 0.0f, 2*t,             1.0f,1.0f,  0.0f,0.0f,1.0f,
    2*h,  0.0f, 2*t,             0.0f,1.0f,  0.0f,0.0f,1.0f,
    2*h,  2*h, 2*t,              0.0f,0.0f,  0.0f,0.0f,1.0f,

    2*h,  2*h, 2*t,              0.0f,0.0f,  0.0f,0.0f,1.0f,
    0.0f, 2*h, 2*t,              1.0f,0.0f,  0.0f,0.0f,1.0f,
    0.0f, 0.0f, 2*t,             1.0f,1.0f,  0.0f,0.0f,1.0f,

    // ================= LEFT (x = 0) =================
    0.0f, 2*h, 2*t,              0.0f,0.0f, -1.0f,0.0f,0.0f,
    0.0f, 2*h, 0.0f,             0.0f,1.0f, -1.0f,0.0f,0.0f,
    0.0f, 0.0f, 0.0f,            1.0f,1.0f, -1.0f,0.0f,0.0f,

    0.0f, 0.0f, 0.0f,            1.0f,1.0f, -1.0f,0.0f,0.0f,
    0.0f, 0.0f, 2*t,             1.0f,0.0f, -1.0f,0.0f,0.0f,
    0.0f, 2*h, 2*t,              0.0f,0.0f, -1.0f,0.0f,0.0f,

    // ================= RIGHT (x = 2*h) =================
    2*h, 2*h, 2*t,               0.0f,1.0f,  1.0f,0.0f,0.0f,
    2*h, 2*h, 0.0f,              0.0f,0.0f,  1.0f,0.0f,0.0f,
    2*h, 0.0f, 0.0f,             1.0f,0.0f,  1.0f,0.0f,0.0f,

    2*h, 0.0f, 0.0f,             1.0f,0.0f,  1.0f,0.0f,0.0f,
    2*h, 0.0f, 2*t,              1.0f,1.0f,  1.0f,0.0f,0.0f,
    2*h, 2*h, 2*t,               0.0f,1.0f,  1.0f,0.0f,0.0f,

    // ================= BOTTOM (y = 0) =================
    0.0f, 0.0f, 0.0f,            1.0f,0.0f,  0.0f,-1.0f,0.0f,
    2*h, 0.0f, 0.0f,             0.0f,0.0f,  0.0f,-1.0f,0.0f,
    2*h, 0.0f, 2*t,              0.0f,1.0f,  0.0f,-1.0f,0.0f,

    2*h, 0.0f, 2*t,              0.0f,1.0f,  0.0f,-1.0f,0.0f,
    0.0f, 0.0f, 2*t,             1.0f,1.0f,  0.0f,-1.0f,0.0f,
    0.0f, 0.0f, 0.0f,            1.0f,0.0f,  0.0f,-1.0f,0.0f,

    // ================= TOP (y = 2*h) =================
    0.0f, 2*h, 0.0f,             1.0f,0.0f,  0.0f,1.0f,0.0f,
    2*h, 2*h, 0.0f,              0.0f,0.0f,  0.0f,1.0f,0.0f,
    2*h, 2*h, 2*t,               0.0f,1.0f,  0.0f,1.0f,0.0f,

    2*h, 2*h, 2*t,               0.0f,1.0f,  0.0f,1.0f,0.0f,
    0.0f, 2*h, 2*t,              1.0f,1.0f,  0.0f,1.0f,0.0f,
    0.0f, 2*h, 0.0f,             1.0f,0.0f,  0.0f,1.0f,0.0f,
};
    
    float floor_vertices[] = {
    // Position                                      UV              Normal
    // Top left
    0.0f, 0.0f, 0.0f,                                0.0f,   0.0f,   0.0f, 0.0f, 1.0f,

    // Top right
    (float)(wallsize*cols_), 0.0f, 0.0f,             100.0f, 0.0f,   0.0f, 0.0f, 1.0f,

    // Bottom left
    0.0f, (float)(wallsize*rows_), 0.0f,             0.0f, 100.0f,   0.0f, 0.0f, 1.0f,

    // Bottom right
    (float)(wallsize*cols_), (float)(wallsize*rows_), 0.0f,
                                                     100.0f, 100.0f,  0.0f, 0.0f, 1.0f
};

    unsigned int indices[]={
        0,1,2,
        2,3,1
    };

    unsigned int wall_VBO,floor_VBO,wall_VAO,floor_VAO,EBO;
    glGenVertexArrays(1,&wall_VAO);
    glGenVertexArrays(1,&floor_VAO);
    glGenBuffers(1,&wall_VBO);
    glGenBuffers(1,&floor_VBO);
    glGenBuffers(1,&EBO);
    
    //VBOS
    glBindVertexArray(wall_VAO);

    glBindBuffer(GL_ARRAY_BUFFER,wall_VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);

    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)(5*sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(floor_VAO);
    glBindBuffer(GL_ARRAY_BUFFER,floor_VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(floor_vertices),floor_vertices,GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(indices),indices,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE,8*sizeof(float),(void*)(5*sizeof(float)));
    glEnableVertexAttribArray(2);


    

    //textures
    unsigned int walltexture;
    glGenTextures(1,&walltexture);
    glBindTexture(GL_TEXTURE_2D,walltexture);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    int width,height,channels;
    stbi_set_flip_vertically_on_load(true);  
    unsigned char *data=stbi_load("../include/container2.png",&width,&height,&channels,4);
    if (data){
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else std::cout << "Failed to load" <<std::endl;

    stbi_image_free(data);


    unsigned int floortexture;
    glGenTextures(1,&floortexture);
    glBindTexture(GL_TEXTURE_2D,floortexture);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);

    stbi_set_flip_vertically_on_load(true);  
    data=stbi_load("../include/container4.png",&width,&height,&channels,4);
    if (data){
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else std::cout << "Failed to load" <<std::endl;

    stbi_image_free(data);

    unsigned int temptorch;
    glGenTextures(1,&temptorch);
    glBindTexture(GL_TEXTURE_2D,temptorch);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);

    stbi_set_flip_vertically_on_load(true);  
    data=stbi_load("../include/temp.png",&width,&height,&channels,4);
    if (data){
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else std::cout << "Failed to load" <<std::endl;

    stbi_image_free(data);
    


    std::vector<std::vector<int>> grid=Generate_Dungeon(100,wallsize,cellrows,cellcols,2, corridorwidth);
    

    glm::mat4 projection=glm::perspective(glm::radians(70.0f), (float)WIDTH/HEIGHT, 0.001f, 5000.0f);
    glm::vec3 camerapos=glm::vec3(float(wallsize*3*1.5),float(wallsize*3*1.5),t);
    glm::vec3 camerafront=glm::vec3(1.0f,0.0f,0.0f);
    glm::vec3 worldup=glm::vec3(0.0f, 0.0f, 1.0f);
    float yaw=0.0f;
    float pitch=0.0f;   
    Camera camera=Camera(camerapos,camerafront,worldup);
   
    Model flashlight("../assets/flashlight/lowPoly.obj");

    Model treasure("../assets/treasure/treasure_chest.glb");
    Model bookcase("../assets/bookcase/bookcase.glb");
    Model crate("../assets/clock/crate.glb");
    Model table("../assets/table/table2.glb");
    






    float dt,currentframe,lastframe;
    lastframe=SDL_GetTicks();

    float sensitivity=0.1f;
    bool flash_on=false;
    float tempy=0.0f;
   
    glEnable(GL_DEPTH_TEST);

    while (running){

        glClearColor(0.0f,0.0f,0.0f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shaderprogram.use();
        shaderprogram.setInt("texture_diffuse1",0);
        shaderprogram.setVec3("lightcolor",glm::vec3(1.0,1.0,1.0));
        shaderprogram.setVec3("lightspot",camera.camerafront);
        //lightshader.setVec3("lightcolor",glm::vec3(1.0,1.0,1.0));
        

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D,walltexture);
        

        glBindVertexArray(wall_VAO);
        
        //glm::mat4 projection=glm::ortho(0.0f,(float)(cols_*wallsize),(float)(rows_*wallsize),0.0f,-100.0f,100.0f);
        glm::mat4 view=camera.getView();
        
        for (int i=0;i<rows_;i++){
            for (int j=0;j<cols_;j++){
                float offsetx=(float)j*wallsize;
                float offsety=(float)i*wallsize;
                glm::mat4 model=glm::mat4(1.0f);
                glm::vec3 pos={offsetx,offsety,0.0f};
                model=glm::translate(model,pos);
                shaderprogram.setMatrix("model",model);
                shaderprogram.setMatrix("projection",projection);
                shaderprogram.setMatrix("view",view);
                if (grid[i][j]==0){
                    continue;
                   
                }
                else if (grid[i][j]==1){
                    glm::vec3 ocolor=glm::vec3(1.0f,0.0f,0.0f);
                    shaderprogram.setVec3("ocolor",ocolor);
                    glDrawArrays(GL_TRIANGLES,0,36);
                    
                }
                else if (grid[i][j]==-1){
                    continue;
                    
                }
                else if (grid[i][j]==-2){
                    //drawing chest 
                    glm::vec3 normw=glm::vec3(1.0f);
                    if (grid[i+1][j]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*j),(float)(wallsize*(i+1)),0.0f);
                    if (grid[i-1][j]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*j),(float)(wallsize*(i-1)),0.0f);
                    if (grid[i][j+1]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*(j+1)),(float)(wallsize*i),0.0f);
                    if (grid[i][j-1]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*(j-1)),(float)(wallsize*i),0.0f);
                    normw=glm::normalize(normw);
                    model=glm::translate(model,normw*5.0f);
                    model=glm::scale(model,glm::vec3(0.25f,0.25f,0.25f));
                    shaderprogram.setMatrix("model",model);
                    treasure.Draw(shaderprogram);
                    glActiveTexture(GL_TEXTURE0);
                    glBindTexture(GL_TEXTURE_2D,walltexture);
                    glBindVertexArray(wall_VAO);
                    
                }
                else if (grid[i][j]==-3){
                    glm::vec3 normw=glm::vec3(1.0f);
                    if (grid[i+1][j]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*j),(float)(wallsize*(i+1)),0.0f);
                    if (grid[i-1][j]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*j),(float)(wallsize*(i-1)),0.0f);
                    if (grid[i][j+1]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*(j+1)),(float)(wallsize*i),0.0f);
                    if (grid[i][j-1]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*(j-1)),(float)(wallsize*i),0.0f);
                    normw=glm::normalize(normw);
                    float ang=atan2(normw.y,normw.x);
                    
                    model=glm::rotate(model,ang,glm::vec3(0.0f,0.0f,1.0f));
                    model=glm::rotate(model,glm::radians(90.0f),glm::vec3(1.0f,0.0f,0.0f));
                    model=glm::scale(model,glm::vec3(0.35f,0.35f,0.35f));
                    //model=glm::translate(model,normw*tempy); need to fix the offcenter origin 
                    shaderprogram.setMatrix("model",model);
                    bookcase.Draw(shaderprogram);
                    glActiveTexture(GL_TEXTURE0);
                    glBindTexture(GL_TEXTURE_2D,walltexture);
                    glBindVertexArray(wall_VAO);
                }
                else if (grid[i][j]==-4){
                    glm::vec3 normw=glm::vec3(1.0f);
                    if (grid[i+1][j]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*j),(float)(wallsize*(i+1)),0.0f);
                    if (grid[i-1][j]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*j),(float)(wallsize*(i-1)),0.0f);
                    if (grid[i][j+1]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*(j+1)),(float)(wallsize*i),0.0f);
                    if (grid[i][j-1]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*(j-1)),(float)(wallsize*i),0.0f);
                    normw=glm::normalize(normw);
                   
                    model=glm::scale(model,glm::vec3(20.0f,20.0f,20.0f));
                    model=glm::translate(model,glm::vec3(0.0f,0.0f,1.0f)); //need to fix the offcenter origin 
                    shaderprogram.setMatrix("model",model);

               
                    crate.Draw(shaderprogram);
                    
                    glActiveTexture(GL_TEXTURE0);
                    glBindTexture(GL_TEXTURE_2D,walltexture);
                    glBindVertexArray(wall_VAO);
                }
                else if (grid[i][j]==-5){
                    glm::vec3 normw=glm::vec3(1.0f);
                    if (grid[i+1][j]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*j),(float)(wallsize*(i+1)),0.0f);
                    if (grid[i-1][j]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*j),(float)(wallsize*(i-1)),0.0f);
                    if (grid[i][j+1]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*(j+1)),(float)(wallsize*i),0.0f);
                    if (grid[i][j-1]==1) normw=glm::vec3(float(wallsize*j),(float)(wallsize*i),0.0f)-glm::vec3(float(wallsize*(j-1)),(float)(wallsize*i),0.0f);
                    normw=glm::normalize(normw);
                    //float ang=atan2(normw.x,normw.y);
                    //model=glm::translate(model, normw*6.0f);
                    //model=glm::rotate(model,ang,glm::vec3(0.0f,0.0f,1.0f));
                    //model=glm::rotate(model,glm::radians(90.0f),glm::vec3(1.0f,0.0f,0.0f));
                    model=glm::scale(model,glm::vec3(0.4f,0.4f,0.4f));
                    //model=glm::translate(model,normw*tempy); need to fix the offcenter origin 
                    shaderprogram.setMatrix("model",model);

               
                    table.Draw(shaderprogram);
                    
                    glActiveTexture(GL_TEXTURE0);
                    glBindTexture(GL_TEXTURE_2D,walltexture);
                    glBindVertexArray(wall_VAO);
                }

                else{
                    continue;
                }
                
                
            }
        }
        //drawing torch


        glm::mat4 model=glm::mat4(1.0);
        glm::vec3 lightpos=glm::vec3(glm::normalize(glm::cross(camera.camerafront,camera.worldup))*10.0f+camera.camerafront*8.0f+glm::vec3(camera.camerapos.x,camera.camerapos.y,3*h));
        //model=glm::translate(model,camera.camerafront*8.0f);
        //model=glm::translate(model,glm::normalize(glm::cross(camera.camerafront,camera.worldup))*10.0f);
        //model=glm::translate(model,glm::vec3(camera.camerapos.x,camera.camerapos.y,3*h));
        model=glm::translate(model,lightpos);
        model=glm::rotate(model,glm::radians(pitch),glm::normalize(glm::cross(camera.camerafront,camera.worldup)));
        model=glm::rotate(model,glm::radians(yaw),camera.worldup);
        model=glm::rotate(model,glm::radians(67.0f),glm::vec3(0.0f,1.0f,0.0f));
        model=glm::scale(model,glm::vec3(2.0f,2.0f,2.0f));
        shaderprogram.setMatrix("model",model);
        shaderprogram.setVec3("lightpos",lightpos);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D,temptorch);
        flashlight.Draw(shaderprogram);

        //test
        model=glm::mat4(1.0);
        model=glm::translate(model,camerapos);
       //model=glm::rotate(model,glm::radians(90.0f),glm::vec3(1.0f,0.0f,0.0f));
        model=glm::scale(model,glm::vec3(20.0f,20.0f,20.0f));
        shaderprogram.setMatrix("model",model);
        crate.Draw(shaderprogram);
        
        
        



        //drawing floor
        glBindVertexArray(floor_VAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D,floortexture);
        glm::vec3 ocolor=glm::vec3(1.0f,1.0f,1.0f);
        shaderprogram.setVec3("ocolor",ocolor);
        model=glm::mat4(1.0f);
        shaderprogram.setMatrix("model",model);
        glDrawElements(GL_TRIANGLES,6,GL_UNSIGNED_INT,0);

         
        
        const bool* keys = SDL_GetKeyboardState(NULL);  
        currentframe=SDL_GetTicks();
        dt=(currentframe-lastframe)/1000.0f;
        lastframe=currentframe;
        float cameraspeed=250.0f*dt;
        

        if (keys[SDL_SCANCODE_W]) 
        {
            glm::vec3 vcamerapos=camera.camerapos+glm::vec3(camera.camerafront.x,0.0f,0.0f)*cameraspeed+glm::vec3(radius,0.0f,0.0f);
            if (collision_check(vcamerapos,grid)) camera.getCameraMovementX('W',cameraspeed);
            vcamerapos=camera.camerapos+glm::vec3(0.0f,camera.camerafront.y,0.0f)*cameraspeed+glm::vec3(0.0f,radius,0.0f);
            if (collision_check(vcamerapos,grid)) camera.getCameraMovementY('W',cameraspeed);
        }
        

        if (keys[SDL_SCANCODE_S]){
            glm::vec3 vcamerapos=camera.camerapos-glm::vec3(camera.camerafront.x,0.0f,0.0f)*cameraspeed-glm::vec3(radius,0.0f,0.0f);
            if (collision_check(vcamerapos,grid)) camera.getCameraMovementX('S',cameraspeed);
            vcamerapos=camera.camerapos-glm::vec3(0.0f,camera.camerafront.y,0.0f)*cameraspeed-glm::vec3(0.0f,radius,0.0f);
            if (collision_check(vcamerapos,grid)) camera.getCameraMovementY('S',cameraspeed);
            
        } 
        
        if (keys[SDL_SCANCODE_A]){
            glm::vec3 vcamerapos=camera.camerapos-glm::normalize(glm::cross(camera.camerafront,camera.worldup))*cameraspeed;
            if (collision_check(vcamerapos,grid)) camera.getCameraMovement('A',cameraspeed);
        } 
        
        if (keys[SDL_SCANCODE_D]){
            glm::vec3 vcamerapos=camera.camerapos+glm::normalize(glm::cross(camera.camerafront,camera.worldup))*cameraspeed;
            if (collision_check(vcamerapos,grid)) camera.getCameraMovement('D',cameraspeed);
        } 
        if (keys[SDL_SCANCODE_B]){
            tempy+=1;
            std::cout<<tempy<<std::endl;
        } 
        if (keys[SDL_SCANCODE_V]){
            tempy-=1;
            std::cout<<tempy<<std::endl;
        }   

         
        
        
    
        //if (keys[SDL_SCANCODE_SPACE]) camera.camerapos+=camera.worldup*cameraspeed;

        SDL_SetWindowRelativeMouseMode(window, true);

        if (keys[SDL_SCANCODE_SPACE]) SDL_SetWindowRelativeMouseMode(window, false);

        
        while(SDL_PollEvent(&event)){
            
            if (event.type==SDL_EVENT_QUIT) running=false;
            if (event.type==SDL_EVENT_MOUSE_MOTION){
                yaw-=event.motion.xrel*sensitivity;
                pitch-=event.motion.yrel*sensitivity;
            }
            if (event.type==SDL_EVENT_KEY_DOWN){
                if (event.key.scancode==SDL_SCANCODE_F)
                {
                    if (flash_on){
                    shaderprogram.setFloat("flash_on",0.0);
                    flash_on=false;
                } 
                else {
                    shaderprogram.setFloat("flash_on",1.0);
                    flash_on=true;
                    }
                }
            }
        }


        camera.getMouseMovement(yaw,pitch);


    

        SDL_GL_SwapWindow(window);
    }



    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

bool collision_check(glm::vec3 camerapos,std::vector<std::vector<int>> &grid){
    int j=(int)(camerapos.x/wallsize);
    int i=(int)(camerapos.y/wallsize);
    if (i<0 || i>=cols_ || j<0 || j>=rows_) return false;
    if (grid[i][j]==1 && camerapos.z<150.0f) return false;
    if (camerapos.z<0.0f) return false;
    else return true;
}