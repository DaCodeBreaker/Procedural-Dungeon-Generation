#include <model.h>

Model::Model(std::string path){
    loadModel(path);
}


void Model::Draw(Shader &shader){
    for (unsigned int i=0;i<meshes.size();i++){
        meshes[i].Draw(shader);
    }
}

void Model::loadModel(std::string path){
    Assimp::Importer import;
    const aiScene *scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals);	
	
    if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) 
    {
        std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
        return;
    }
    directory = path.substr(0, path.find_last_of('/'));

    processNode(scene->mRootNode, scene);
 
}

void Model::processNode(aiNode *node,const aiScene *scene){
    for(unsigned int i=0;i<node->mNumMeshes;i++){
        aiMesh *mesh=scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(processMesh(mesh,scene));
    }

    for(unsigned int i=0;i<node->mNumChildren;i++){
        processNode(node->mChildren[i],scene);
    }
}

Mesh Model::processMesh(aiMesh *mesh,const aiScene *scene){
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> textures;
     
    for(unsigned int i=0;i<mesh->mNumVertices;i++){
        Vertex vertex;
        glm::vec3 temp;
        temp.x=mesh->mVertices[i].x;
        temp.y=mesh->mVertices[i].y;
        temp.z=mesh->mVertices[i].z;
        vertex.Position=temp;
        if (mesh->HasNormals()) {
            temp.x = mesh->mNormals[i].x;
            temp.y = mesh->mNormals[i].y;
            temp.z = mesh->mNormals[i].z;
            vertex.Normal = temp;
        } 
        else {
            // Fallback normal so your shader doesn't freak out
            vertex.Normal = glm::vec3(0.0f, 1.0f, 0.0f); 
        }
                
       
        if(mesh->mTextureCoords[0]) // does the mesh contain texture coordinates?
        {
            glm::vec2 vec;
            vec.x = mesh->mTextureCoords[0][i].x; 
            vec.y = mesh->mTextureCoords[0][i].y;
            vertex.TexCoords = vec;
        }
        else
            vertex.TexCoords = glm::vec2(0.0f, 0.0f);  

        vertices.push_back(vertex);
    }

    //indices
    for(unsigned int i=0;i<mesh->mNumFaces;i++){
        aiFace face=mesh->mFaces[i];
        for(unsigned int j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);
    }

    if(mesh->mMaterialIndex >= 0)
    {
        aiMaterial *material=scene->mMaterials[mesh->mMaterialIndex];
        
        std::vector <Texture> diffuseMaps =loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse",scene);
        textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
    
        if(diffuseMaps.empty())
        {
            std::vector<Texture> basecolMaps = loadMaterialTextures(material,aiTextureType_BASE_COLOR,"texture_diffuse",scene); //temporary
            textures.insert(textures.end(), basecolMaps.begin(), basecolMaps.end());
        }
        std::vector<Texture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular",scene); //not implemented yet 
        textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());;
        std::vector<Texture> normMaps = loadMaterialTextures(material,aiTextureType_NORMALS,"texture_normal",scene);
        textures.insert(textures.end(), normMaps.begin(), normMaps.end());
        
        
        //std::cout << "Base Color: " << material->GetTextureCount(aiTextureType_BASE_COLOR) << '\n';
        //std::cout << "Diffuse   : " << material->GetTextureCount(aiTextureType_DIFFUSE) << '\n';
        
    }

    return Mesh(vertices, indices, textures);

}

std::vector<Texture> Model::loadMaterialTextures(aiMaterial *mat,aiTextureType type,std::string typeName,const aiScene *scene){
    std::vector<Texture> temp;

    for(unsigned int i=0;i<mat->GetTextureCount(type);i++){
        aiString str;
        mat->GetTexture(type, i, &str);
        Texture texture;
        std::string filename=std::string(str.C_Str());
        if (filename[0]=='*') texture.id=loadEmbedded(scene,std::stoi(filename.substr(1)));
        else texture.id = TextureFromFile(str.C_Str(), directory);
        
        texture.type = typeName;
        texture.path = str.C_Str();
        temp.push_back(texture);
        //std::cout << "Assimp path: " << str.C_Str() << '\n';
        
    }
    return temp;
}
unsigned int Model::TextureFromFile(const char *path, const std::string &directory)
{
    
    std::string filename = std::string(path);
    std::cout << "Trying to load: " << filename << '\n';
    filename = directory + "/" + filename;

    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char *data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}

unsigned int Model::loadEmbedded(const aiScene *scene,int index){
    const aiTexture* tex = scene->mTextures[index];
    int width,height,nrComponents;
    unsigned int textureID;
    glGenTextures(1, &textureID);
    if (tex->mHeight == 0){
        unsigned char *data=stbi_load_from_memory((unsigned char*)tex->pcData,tex->mWidth,&width,&height,&nrComponents,0);
        if (data)
        {
            GLenum format;
            if (nrComponents == 1)
                format = GL_RED;
            else if (nrComponents == 3)
                format = GL_RGB;
            else if (nrComponents == 4)
                format = GL_RGBA;

            glBindTexture(GL_TEXTURE_2D, textureID);
            glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            stbi_image_free(data);
        }
        else
        {
            std::cout << "Texture failed to load at path:"<<std::endl;
            stbi_image_free(data);
        }

        return textureID;
    }
    else return 0;
}