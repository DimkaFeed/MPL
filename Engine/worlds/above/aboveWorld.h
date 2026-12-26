#pragma once

#include "../World.h"
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>

#include <vector>

#include <Engine/Tilemap/TileMap.h>
#include <Engine/TextureLib.h>

#include <Engine/Noise/PerlinNoise.h>
#include <Engine/Random.h>

#include <Shared/Network/PacketType.h>
#include <Shared/WorldType.h>
#include <Shared/TileType.h>

#include <math.h>

class AboveWorld : public World {
private:
	struct Object {
		ObjectType type;
		std::optional<sf::Sprite> sprite;
		unsigned int position = 0;

		Object() {}
		Object(ObjectType objectType, unsigned int pos) :
			type(objectType), position(pos){}
	};

	sf::RenderTexture mapTexture;
	std::optional<sf::Sprite> mapSprite;

	sf::Texture tilemapTexture;
	std::optional<sf::Sprite> tile;

	std::vector<TileType> tiles;
	std::vector<Object> objects;

	TileGrid tileGrid;
	TilePalette palette;

	TexturePalette ObjectsPalette;

	int GrassCount = 0;

	void GenerateObjects();
public:
	AboveWorld();

	void GenerateCircleWorld(sf::Vector2u size);
	void GeneratePerlinWorld(sf::Vector2u size);


	void SendWorld(sf::TcpSocket* socket) override;
	void GetWorld(sf::Packet& packet) override;
	void GenerateTexture() override;
	void Draw(sf::RenderTarget& window) override;

	const sf::Vector2f getPosition() const { return mapSprite->getPosition(); }

	std::vector<sf::Sprite*> getSprites();

	void outMap();
};
