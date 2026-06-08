#pragma once

#include <vector>

#include "model/structures/vertex.hpp"
#include "model/structures/texture.hpp"

#include "shader/shader.hpp"

namespace mgr {
class Mesh {
  public:
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices,
         std::vector<Texture> textures);

    void draw(Shader &shader);

  private:
    unsigned int _VAO;
    unsigned int _VBO;
    unsigned int _EBO;

    std::vector<Vertex> _vertices;
    std::vector<unsigned int> _indices;
    std::vector<Texture> _textures;

    void setupMesh();
};
} // namespace mgr