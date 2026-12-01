#include "mee/render/texture-manager.hpp"
#include <mee/utils/render/animation.hpp>
#include <fstream>

std::vector<TextureID> loadTexturesFromDir(TextureManager& man, const std::string& folderPath, const std::string& ext){
    std::vector<TextureID> textures;
    int index = 1;

    while (true) {
        std::string fullPath = folderPath + "/" + std::to_string(index) + ext;
        std::ifstream file(fullPath);

        if (!file.good()) {
            break;
        }

        textures.push_back(man.loadTexture(fullPath));
        index++;
    }

    return textures;
}
