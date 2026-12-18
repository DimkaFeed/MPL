#include "Player.h"

Player::Player(const sf::String& n, sf::Font& font) : name(n), nameText(font) {
	shape.setSize({ 100, 100 });
	shape.setOrigin({ 50, 50 });
	shape.setFillColor(sf::Color::Green);

	nameText.setCharacterSize(24);
	nameText.setString(name);
	nameText.setFillColor(sf::Color::Magenta);
	nameText.setOrigin({nameText.getLocalBounds().size.x / 2, 75});
}

bool Player::Move()
{
	sf::Vector2f offset = { 0,0 };

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) offset.y -= 5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) offset.y += 5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) offset.x -= 5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) offset.x += 5;

	position += offset;
	shape.setPosition(position);
	nameText.setPosition(position);

	return (offset.x != 0 || offset.y != 0);
}

void Player::setPosition(sf::Vector2f np){
	position = np;
	shape.setPosition(position);
	nameText.setPosition(position);
}

void Player::Draw(sf::RenderTarget& window){
	window.draw(shape);
	window.draw(nameText);
}
