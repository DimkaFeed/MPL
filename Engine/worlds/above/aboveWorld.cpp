#include "aboveWorld.h"

AboveWorld::AboveWorld() : palette("assets/tilemap.png") {
	if (!tilemapTexture.loadFromFile("assets/tilemap.png"))
		std::cout << "error load tilemap texture\n";
	else {
		tileGrid.NewLayout("world");
		tileGrid.SetLayout("world");
		palette.AddTile(Tile("Grass", { 16, 16 }, 8, { 0,0 }, { 16, 0}));
	}
}

void AboveWorld::GenerateCircleWorld(sf::Vector2u size){
	std::cout << "Generate circle world\n";

	worldSize = size;
	tiles.clear();

	sf::Vector2u center = { size.x / 2, size.y / 2 };
	float radius = (size.x > size.y) ? size.y / 2 : size.x / 2;

	for (int y = 0; y < size.y; y++) {
		for (int x = 0; x < size.x; x++) {
			sf::Vector2f offset = { (float)center.x - x, (float)center.y - y };
			float lenght = std::sqrt(offset.x * offset.x + offset.y * offset.y);
			if (lenght > radius) tiles.push_back(TileType::Empty);
			else tiles.push_back(TileType::Grass);
		}
	}
	outMap();
}

void AboveWorld::SendWorld(sf::TcpSocket* socket){
	std::cout << "Pack world\n";
	sf::Packet packet;
	packet << PacketType::getWorld << WorldType::above << worldSize.x << worldSize.y;
	for (auto tile : tiles) {
		packet << tile;
	}

	std::cout << "Send world\n";
	socket->send(packet);
}

void AboveWorld::GetWorld(sf::Packet& packet){
	packet >> worldSize.x >> worldSize.y;

	for (int i = 0; i < worldSize.x * worldSize.y; i++) {
		TileType tt;
		packet >> tt;
		tiles.push_back(tt);
	}
	std::cout << "load world: " << worldSize.x << " : " << worldSize.y << "; " << tiles.size() << std::endl;

	GenerateTexture();
}

void AboveWorld::GenerateTexture(){
	std::cout << "Generating texture world\n";

	tile.emplace(tilemapTexture);

	tileGrid.ResizeGrid(worldSize);
	tileGrid.ResizeCell({ 16,16 });

	mapTexture.resize({ worldSize.x * 16, worldSize.y * 16 });
	mapTexture.clear(sf::Color::Transparent);

	tileGrid.Clear();

	for (int y = 0; y < worldSize.y; y++) {
		for (int x = 0; x < worldSize.x; x++) {
			if (tiles[x + y * worldSize.x] == TileType::Grass) {
				/*tile->setTextureRect({ {0, 0},{16, 16} });
				tile->setPosition({ (float)x * 16, (float)y * 16 });
				mapTexture.draw(*tile);*/
				tileGrid.SetTile({ x,y }, "Grass");
			}
		}
	}

	tileGrid.SetTilesRect(palette, "Grass");
	tileGrid.DrawOnTexture(mapTexture, palette);
	mapTexture.display();
	
	mapSprite.emplace(mapTexture.getTexture());

	mapSprite->setOrigin({mapSprite->getLocalBounds().size.x / 2, mapSprite->getLocalBounds().size.y / 2});
	mapSprite->setPosition({0,0});

	std::cout << "map origin: " << mapSprite->getOrigin().x << " " << mapSprite->getOrigin().y <<
		std::endl << "map position: " << mapSprite->getPosition().x << " " << mapSprite->getPosition().y << std::endl;

	std::cout << "Sprite created: " << mapSprite.has_value() << std::endl;
}

void AboveWorld::Draw(sf::RenderTarget& window){
	if (mapSprite) window.draw(*mapSprite);
	else std::cout << "error draw map\n";
}

void AboveWorld::outMap() {
	for (int y = 0; y < worldSize.y; y++) {
		for (int x = 0; x < worldSize.x; x++) {
			std::cout << static_cast<int>(tiles[x + y*worldSize.x]);
		}
		std::cout << std::endl;
	}
}