#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>

#include <Shared/Network/PacketType.h>

class Player {
private:
	sf::Vector2f position;
	sf::RectangleShape shape;
	sf::String name;

	sf::Text nameText;

	sf::View playerView;

	bool skinLoad = false;
	bool defaultSkin = true;
	sf::Texture skin;

public:
	Player(const sf::String& n, sf::Font& font);

	void requestSkin(sf::TcpSocket& socket);
	void loadSkin(sf::Packet& packet);

	bool Move();
	const sf::Vector2f getPosition() { return position; }

	void setPosition(sf::Vector2f np);

	void Draw(sf::RenderTarget& window);

	const sf::String& getName() { return name; }
	sf::View& getView() { return playerView; }
};