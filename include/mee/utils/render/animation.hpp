#include "mee/render/texture-manager.hpp"
#include <vector>
#include <string>

std::vector<TextureID> loadTexturesFromDir(TextureManager& man, const std::string& path, const std::string& ext = ".png");
