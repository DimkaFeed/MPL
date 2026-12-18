#pragma once

#include <SFML/Network.hpp>
#include <memory>

class PlayerData {
private:
	sf::String name;

public:
	std::unique_ptr<sf::TcpSocket> socket;
	bool connected = true;
	sf::Vector2f position = {0, 0};

	PlayerData(const sf::String& n, std::unique_ptr<sf::TcpSocket> s) :
		name(n), socket(std::move(s)) {}

	const sf::String& getName() const { return name; }

};