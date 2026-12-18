#pragma once

#include <SFML/Graphics.hpp>

class Player {
private:
	sf::Vector2f position;
	sf::RectangleShape shape;
	sf::String name;

	sf::Text nameText;

public:
	Player(const sf::String& n, sf::Font& font);

	bool Move();
	const sf::Vector2f getPosition() { return position; }

	void setPosition(sf::Vector2f np);

	void Draw(sf::RenderTarget& window);

	const sf::String& getName() { return name; }
};