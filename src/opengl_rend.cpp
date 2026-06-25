#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <shader.h>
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
#define wallsize 20

int cellrows=30;
int cellcols=30;
int rows_ (cellrows*2+1);
int cols_ (cellcols*2+1);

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
    float h=(float)wallsize/2.0f;
    float t=h*4.0f;
    float vertices[] = {
    // back face (z = 0)
    0.0f, 0.0f, 0.0f,
    2*h,  0.0f, 0.0f,
    2*h,  2*h,  0.0f,
    2*h,  2*h,  0.0f,
    0.0f, 2*h,  0.0f,
    0.0f, 0.0f, 0.0f,

    // front face (z = 2*t)
    0.0f, 0.0f, 2*t,
    2*h,  0.0f, 2*t,
    2*h,  2*h,  2*t,
    2*h,  2*h,  2*t,
    0.0f, 2*h,  2*t,
    0.0f, 0.0f, 2*t,

    // left face (x = 0)
    0.0f, 2*h,  2*t,
    0.0f, 2*h,  0.0f,
    0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 2*t,
    0.0f, 2*h,  2*t,

    // right face (x = 2*h)
    2*h, 2*h,  2*t,
    2*h, 2*h,  0.0f,
    2*h, 0.0f, 0.0f,
    2*h, 0.0f, 0.0f,
    2*h, 0.0f, 2*t,
    2*h, 2*h,  2*t,

    // bottom face (y = 0)
    0.0f, 0.0f, 0.0f,
    2*h,  0.0f, 0.0f,
    2*h,  0.0f, 2*t,
    2*h,  0.0f, 2*t,
    0.0f, 0.0f, 2*t,
    0.0f, 0.0f, 0.0f,

    // top face (y = 2*h)
    0.0f, 2*h,  0.0f,
    2*h,  2*h,  0.0f,
    2*h,  2*h,  2*t,
    2*h,  2*h,  2*t,
    0.0f, 2*h,  2*t,
    0.0f, 2*h,  0.0f
};
    
    float floor_vertices[]={
        0.0f, 0.0f, 0.0f,                            //top left 
        (float)(wallsize*cols_), 0.0f, 0.0f,               //top right 
        0.0f,(float)(wallsize*rows_),0.0f,                 //bottom left 
        (float)(wallsize*cols_),(float)(wallsize*rows_),0.0f,    //bottom right
    };

    unsigned int indices[]={
        0,1,2,
        2,3,1
    };

    unsigned int VBO,wall_VAO,floor_VAO,EBO;
    glGenVertexArrays(1,&wall_VAO);
    glGenBuffers(1,&VBO);
    glGenBuffers(1,&EBO);

    glBindVertexArray(wall_VAO);

    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);

    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,EBO);
    //glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(indices),indices,GL_STATIC_DRAW);

    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    //glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),(void*)(3*sizeof(float)));
    //glEnableVertexAttribArray(1);

    //VBO
    std::vector<std::vector<int>> grid=Generate_Dungeon(100,wallsize,cellrows,cellcols,2);
    glEnable(GL_DEPTH_TEST);
    glm::mat4 projection=glm::perspective(glm::radians(45.0f), (float)WIDTH/HEIGHT, 0.1f, 5000.0f);

    glm::vec3 camerapos=glm::vec3(float(wallsize)*cols_/2.0f,float(wallsize)*rows_/2.0f,1500.0f);
    glm::vec3 camerafront=glm::vec3(0.0f,0.0f,-1.0f);
    glm::vec3 cameraup=glm::vec3(0.0f, 1.0f, 0.0f);
    
    float dt,currentframe,lastframe;
    lastframe=SDL_GetTicks();


    float yaw=-90.0f;
    float pitch=0.0f;
    float sensitivity=0.001f;
    while (running){

        glClearColor(0.0f,0.0f,0.0f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shaderprogram.use();
        glBindVertexArray(VAO);
        
        //glm::mat4 projection=glm::ortho(0.0f,(float)(cols_*wallsize),(float)(rows_*wallsize),0.0f,-100.0f,100.0f);
        glm::vec3 target=camerapos+camerafront;
        glm::mat4 view=glm::lookAt(camerapos,target,cameraup );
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
                    glm::vec3 ocolor=glm::vec3(1.0f,1.0f,1.0f);
                    shaderprogram.setVec3("ocolor",ocolor);
                }
                else if (grid[i][j]==1){
                    glm::vec3 ocolor=glm::vec3(1.0f,0.0f,0.0f);
                    shaderprogram.setVec3("ocolor",ocolor);
                }
                else if (grid[i][j]==-1){
                    glm::vec3 ocolor=glm::vec3(0.0f,0.0f,1.0f);
                    shaderprogram.setVec3("ocolor",ocolor);
                }
                else{
                    continue;
                    glm::vec3 ocolor=glm::vec3(0.0f,1.0f,0.0f);
                    shaderprogram.setVec3("ocolor",ocolor);
                }
                glDrawArrays(GL_TRIANGLES,0,36);
                
            }
        }


        const bool* keys = SDL_GetKeyboardState(NULL);  
        currentframe=SDL_GetTicks();
        dt=(currentframe-lastframe)/1000.0f;
        lastframe=currentframe;
        float cameraspeed=300.0f*dt;
        
        if (keys[SDL_SCANCODE_W]) 
        {
            camerapos+=camerafront*cameraspeed;
        }
        

        if (keys[SDL_SCANCODE_S]){
            camerapos-=camerafront*cameraspeed;
        } 
        
        if (keys[SDL_SCANCODE_A]) camerapos-=glm::normalize(glm::cross(camerafront,cameraup))*cameraspeed;
        
        if (keys[SDL_SCANCODE_D]) camerapos+=glm::normalize(glm::cross(camerafront,cameraup))*cameraspeed;

        //if (keys[SDL_SCANCODE_SPACE]) camerapos+=cameraup*cameraspeed;

        SDL_SetWindowRelativeMouseMode(window, true);

        if (keys[SDL_SCANCODE_SPACE]) SDL_SetWindowRelativeMouseMode(window, false);

        
        while(SDL_PollEvent(&event)){
            
            if (event.type==SDL_EVENT_QUIT) running=false;
            if (event.type==SDL_EVENT_MOUSE_MOTION){
                yaw+=event.motion.xrel*sensitivity;
                pitch-=event.motion.yrel*sensitivity;
            }
        }
        //if (yaw<-180.0f) yaw=-180.0f;
        //if (yaw>0.0f) yaw=0.0f;

        if (pitch >89.0f) pitch=89.0f;
        if (pitch<-89.0f) pitch=-89.0f;
        glm::vec3 direction=glm::vec3(1.0f);
        direction.x=cos(pitch)*cos(yaw);
        direction.y=sin(pitch);
        direction.z=cos(pitch)*sin(yaw);
        camerafront=glm::normalize(direction);

        SDL_GL_SwapWindow(window);
    }



    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
