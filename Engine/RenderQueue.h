#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>

class RenderQueue {
private:
	std::vector<sf::Sprite*> sprites;

public:
	void Add(sf::Sprite& sprite) { sprites.push_back(&sprite); }
	void Add(const std::vector<sf::Sprite*>& sprites);

	void Sort();
	void Sort(sf::Sprite& sprite);

	void Draw(sf::RenderTarget& target);
};