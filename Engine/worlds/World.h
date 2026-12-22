#pragma once

#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>
#include <Shared/Network/PacketType.h>

#include <Shared/WorldType.h>

class World {
protected:
	sf::Vector2u worldSize;

public:
	virtual void SendWorld(sf::TcpSocket* socket) = 0;
	virtual void GetWorld(sf::Packet& packet) = 0;
	virtual void GenerateTexture() = 0;
	virtual void Draw(sf::RenderTarget& target) = 0;
};