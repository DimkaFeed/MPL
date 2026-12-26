#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

#include "Random.h"

struct Texture {
	sf::String name;
	sf::Vector2u size;
	std::vector<sf::Vector2u> positions;

	sf::IntRect GetRandomRect();

	Texture(const sf::String& n, sf::Vector2u position, sf::Vector2u size);
	Texture(const sf::String& n, sf::Vector2u size, unsigned int num, 
		sf::Vector2i pos, sf::Vector2i offset);
};

class TexturePalette {
private:
	sf::Texture texture;
	bool textureLoad = true;

	std::vector<Texture> textures;

	Texture GetTextureByName(const  sf::String& n);

public:
	TexturePalette(const std::string& filePath);
	bool isLoaded() const { return textureLoad; }
	
	void AddTexture(const Texture& newTexture) { textures.push_back(newTexture); }

	void GetTexture(const sf::String& name, std::optional<sf::Sprite>& sprite);
};