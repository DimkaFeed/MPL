#include "aboveWorld.h"

AboveWorld::AboveWorld() : palette("assets/tilemap.png"), ObjectsPalette("assets/tilemap.png") {
	if (!tilemapTexture.loadFromFile("assets/tilemap.png"))
		std::cout << "error load tilemap texture\n";
	else {
		tileGrid.NewLayout("world");
		tileGrid.SetLayout("world");
		palette.AddTile(Tile("Ocean", { 16, 16 }, 8, { 0,0 }, { 16, 0 }));
		palette.AddTile(Tile("Water", { 16, 16 }, 8, { 0,16 }, { 16, 0 }));
		palette.AddTile(Tile("Sand", { 16, 16 }, 8, { 0,32 }, { 16, 0 }));
		palette.AddTile(Tile("Grass", { 16, 16 }, 8, { 0,48 }, { 16, 0 }));
		palette.AddTile(Tile("Mountain", { 16, 16 }, 8, { 0,64 }, { 16, 0 }));
	}

	if (ObjectsPalette.isLoaded()) {
		ObjectsPalette.AddTexture(Texture("Tree", { 32, 48 }, 2, { 128, 0 }, {32, 0}));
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

void AboveWorld::GeneratePerlinWorld(sf::Vector2u size) {
	std::cout << "Generate perlin world\n";
	worldSize = size;
	tiles.assign(size.x * size.y, TileType::Empty);

	float scale = .02f;

	PerlinNoise noise(MyRandom(0, 2147483647));
	for (int y = 0; y < size.y; y++) {
		for (int x = 0; x < size.x; x++) {
			int ipos = x + y * size.x;
			float height = noise.GetNoise(x*scale, y*scale);
			
			if (height < -.2f)  tiles[ipos] = TileType::Ocean;
			else if (height < 0)  tiles[ipos] = TileType::Water;
			else if (height < .15f)  tiles[ipos] = TileType::Sand;
			else if (height < .6f) { tiles[ipos] = TileType::Grass; GrassCount++; }
			else tiles[ipos] = TileType::Mountain;
		}
	}
	GenerateObjects();
}

void AboveWorld::GenerateObjects(){
	int treesCount = GrassCount / 50 + MyRandom(-10, 10);

	for (int i = 0; i < treesCount; i++) {
		unsigned int iPos = 0;
		while (true) {
			iPos = MyRandom(0, tiles.size());
			if (
				tiles[iPos] == TileType::Grass) {
				break;
			}
		}
		objects.push_back(Object(ObjectType::Tree, iPos));
	}
}

void AboveWorld::SendWorld(sf::TcpSocket* socket){
	std::cout << "Pack world\n";
	sf::Packet packet;
	packet << PacketType::getWorld << WorldType::above << worldSize.x << worldSize.y;
	for (auto tile : tiles) {
		packet << tile;
	}
	packet << objects.size();
	for (auto obj : objects) {
		packet << obj.type << obj.position;
	}

	std::cout << "Send world\n";
	socket->send(packet);
}

void AboveWorld::GetWorld(sf::Packet& packet){
	packet >> worldSize.x >> worldSize.y;
	tiles.clear();

	for (int i = 0; i < worldSize.x * worldSize.y; i++) {
		TileType tt;
		packet >> tt;
		tiles.push_back(tt);
	}
	std::cout << "load world: " << worldSize.x << " : " << worldSize.y << "; " << tiles.size() << std::endl;

	size_t objectsCount = 0;
	packet >> objectsCount;
	std::cout << "load objects " << objectsCount << std::endl;
	for (size_t i = 0; i < objectsCount; i++) {
		Object obj;
		packet >> obj.type >> obj.position;
		
		std::cout << "new object: " << static_cast<int>(obj.type) << " " << obj.position << std::endl;

		switch (obj.type) {
		case ObjectType::Tree: 
			std::cout << "new tree\n";
			ObjectsPalette.GetTexture("Tree", obj.sprite);
			if (obj.sprite) obj.sprite->setOrigin({ 16,32 });
			else std::cerr << "sprite is null\n";
			break;
		}
		sf::Vector2i pos;
		pos.x = obj.position % worldSize.x;
		pos.y = obj.position / worldSize.x;

		obj.sprite->setPosition({ (float)pos.x * 16, (float)pos.y * 16 });

		objects.push_back(obj);
	}

	GenerateTexture();
}

void AboveWorld::GenerateTexture(){
	std::cout << "Generating texture world\n";

	tileGrid.ResizeGrid(worldSize);
	tileGrid.ResizeCell({ 16,16 });

	mapTexture.resize({ worldSize.x * 16, worldSize.y * 16 });
	mapTexture.clear(sf::Color::Transparent);

	tileGrid.Clear();
	std::cout << std::endl;

	for (int y = 0; y < worldSize.y; y++) {
		for (int x = 0; x < worldSize.x; x++) {
			TileType tt = tiles[x + y * worldSize.x];
			switch (tt) {
			case TileType::Ocean: 
				tileGrid.SetTile({ x,y }, "Ocean"); 
				std::cout << "O";
				break;
			case TileType::Water: 
				tileGrid.SetTile({ x,y }, "Water"); 
				std::cout << "W";
				break;
			case TileType::Sand: 
				tileGrid.SetTile({ x,y }, "Sand"); 
				std::cout << "S";
				break;
			case TileType::Grass: 
				tileGrid.SetTile({ x,y }, "Grass"); 
				std::cout << "G";
				break;
			case TileType::Mountain: 
				tileGrid.SetTile({ x,y }, "Mountain"); 
				std::cout << "M";
				break;
			}
		}
		std::cout << std::endl;
	}

	tileGrid.SetTilesRect(palette);
	tileGrid.DrawOnTexture(mapTexture, palette);
	mapTexture.display();
	
	mapSprite.emplace(mapTexture.getTexture());

	sf::Vector2f offset({ mapSprite->getLocalBounds().size.x / 2, mapSprite->getLocalBounds().size.y / 2 });
	mapSprite->setOrigin(offset);
	mapSprite->setPosition({0,0});

	for (auto& obj : objects) {
		obj.sprite->move(-offset);
	}

	std::cout << "map origin: " << mapSprite->getOrigin().x << " " << mapSprite->getOrigin().y <<
		std::endl << "map position: " << mapSprite->getPosition().x << " " << mapSprite->getPosition().y << std::endl;

	std::cout << "Sprite created: " << mapSprite.has_value() << std::endl;

}

void AboveWorld::Draw(sf::RenderTarget& window){
	if (mapSprite) window.draw(*mapSprite);
	else std::cout << "error draw map\n";
}

std::vector<sf::Sprite*> AboveWorld::getSprites(){
	std::vector<sf::Sprite*> sprites;
	for (auto& object : objects) {
		if (object.sprite.has_value()) {
			sprites.push_back(&*object.sprite);
		}
	}
	return sprites;
}

void AboveWorld::outMap() {
	for (int y = 0; y < worldSize.y; y++) {
		for (int x = 0; x < worldSize.x; x++) {
			std::cout << static_cast<int>(tiles[x + y*worldSize.x]);
		}
		std::cout << std::endl;
	}
}