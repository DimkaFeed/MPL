#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>

#include <Shared/Network/PacketType.h>

#include <Engine/Animation/Animator.h>

class Player {
private:
	sf::Vector2f position;
	sf::Vector2f offset;
	std::optional<sf::Sprite> shape;
	sf::String name;

	sf::Text nameText;

	sf::View playerView;

	bool defaultSkin = true;
	sf::Texture skin;

	Animator animator;

	enum class Direction {
		top, right, bottom, left
	};
	Direction direction = Direction::bottom;
	sf::Clock movementClock;

public:
	Player(const sf::String& n, sf::Font& font);

	void requestSkin(sf::TcpSocket& socket);
	void loadSkin(sf::Packet& packet);
	bool skinIsLoaded() { return shape.has_value(); }

	bool Move();
	const sf::Vector2f getPosition() { return position; }

	void setPosition(sf::Vector2f np);

	void UpdateAnimation();

	void Draw(sf::RenderTarget& window);
	sf::Sprite* GetSprite() { return shape ? &*shape : nullptr; }

	const sf::String& getName() { return name; }
	sf::View& getView() { return playerView; }
};