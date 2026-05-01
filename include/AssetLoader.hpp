#ifndef ASSETLOADER_H
#define ASSETLOADER_H

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <string>

/*
    CM sur les classes : petite classe utilitaire qui centralise
    le chargement des ressources (images et police).
*/
class AssetLoader {
public:
    static bool loadTexture(sf::Texture& texture,
                            const std::string& path1,
                            const std::string& path2 = "");

    static bool loadFont(sf::Font& font,
                         const std::string& path1 = "",
                         const std::string& path2 = "");
};

#endif
