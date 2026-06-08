#pragma once

#include <string>
#include <vector>

#include "assimp/Importer.hpp"
#include "assimp/mesh.h"
#include "assimp/scene.h"

#include "shader/shader.hpp"
#include "model/mesh/mesh.hpp"

namespace mgr {
class Model {
  public:
    Model(const std::string &path);
    void draw(Shader &shader);

  private:
    std::vector<Mesh> _meshes;
    std::string _directory;
    std::vector<Texture> _texturesLoaded;

    void loadModel(std::string path);

    void processNode(aiNode *node, const aiScene *scene);
    Mesh processMesh(aiMesh *mesh, const aiScene *scene);

    std::vector<Texture> loadMaterialTextures(aiMaterial *mat,
                                              aiTextureType type,
                                              std::string typeName);
};
} // namespace mgr