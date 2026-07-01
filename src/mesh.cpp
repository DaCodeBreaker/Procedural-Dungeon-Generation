#include <mesh.h>

Mesh::Mesh(std::vector<Vertex> vertices,std::vector<unsigned int> indices,std::vector<Texture> textures){
    this->vertices=vertices;
    this->indices=indices;
    this->textures=textures;

    setupMesh();
}



void Mesh::setupMesh(){
    glGenVertexArrays(1,&VAO);
    glGenBuffers(1,&VBO);
    glGenBuffers(1,&EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glBufferData(GL_ARRAY_BUFFER,vertices.size()*sizeof(Vertex),&vertices[0],GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,indices.size()*sizeof(unsigned int),&indices[0],GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof(Vertex,Normal));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*)offsetof(Vertex,TexCoords));

    glBindVertexArray(0);
}

void Mesh::Draw(Shader &shader){

    unsigned int diffuseNo=1;
    unsigned int normalNo=1;
    unsigned int specularNo=1;
    unsigned int heightNo=1;
   
    for(int i=0;i<textures.size();i++){

        glActiveTexture(GL_TEXTURE0+i);

        std::string number;
        std::string name=textures[i].type;
        if (name=="texture_diffuse") number=std::to_string(diffuseNo++);
        else if(name=="texture_specular") number=std::to_string(specularNo++);
        else if(name=="texture_normal") number=std::to_string(normalNo++);
        else if(name=="texture_height") number=std::to_string(heightNo++);
        
        glUniform1i(glGetUniformLocation(shader.progID,(name+number).c_str()),i);
        glBindTexture(GL_TEXTURE_2D,textures[i].id);
    }

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES,(unsigned int)indices.size(),GL_UNSIGNED_INT,0);

    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
}
    