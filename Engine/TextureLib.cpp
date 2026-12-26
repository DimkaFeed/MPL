#include "TextureLib.h"

sf::IntRect Texture::GetRandomRect(){
	if (positions.empty()) {
		std::cerr << "texture rects is null: " << name.toAnsiString() << std::endl;
		return sf::IntRect();
	}
	return { (sf::Vector2i)positions[MyRandom(0, positions.size()-1)], (sf::Vector2i)size};
}

Texture::Texture(const sf::String& n, sf::Vector2u position, sf::Vector2u size):
	name(n), size(size) { positions.push_back(position);}

Texture::Texture(
	const sf::String& n, sf::Vector2u size, 
	unsigned int num, sf::Vector2i pos, sf::Vector2i offset) :
	name(n),size(size)
{
	for(unsigned int i = 0; i < num; i++){
		positions.push_back({
			(unsigned int)(pos.x + offset.x * i),
			(unsigned int)(pos.y + offset.y * i)
			});
	}
}

Texture TexturePalette::GetTextureByName(const sf::String& n){
	for (auto& t : textures) {
		if (t.name == n) return t;
	}
	std::cout << "texture " << n.toAnsiString() << " not find\n";
}

TexturePalette::TexturePalette(const std::string& filePath) {
	if (!texture.loadFromFile(filePath)) {
		std::cerr << "Error load texture palette: " << filePath << std::endl;
		textureLoad = false;
	}
}

void TexturePalette::GetTexture(const sf::String& name, std::optional<sf::Sprite>& sprite){
	if(textureLoad) sprite.emplace(texture);
	if(sprite) sprite->setTextureRect(GetTextureByName(name).GetRandomRect());
}
