#include "Player.h"

Player::Player(const sf::String& n, sf::Font& font) : name(n), nameText(font) {
	shape.setSize({ 32, 32 });
	shape.setOrigin({ 16, 16 });
	shape.setFillColor(sf::Color::Green);

	nameText.setCharacterSize(24);
	nameText.setString(name);
	nameText.setFillColor(sf::Color::Magenta);
	nameText.setOrigin({nameText.getLocalBounds().size.x / 2, 48});

	playerView.setSize({ 1920, 1080 });
	playerView.zoom(.75f);
}

void Player::requestSkin(sf::TcpSocket& socket) {
	if (!skin.loadFromFile("assets/skins/" + name.toAnsiString() + ".png")) {
		std::cout << "request skin: " << name << std::endl;
		sf::Packet packet;
		packet << PacketType::requestSkin << name;
		socket.send(packet);
		return;
	}
	std::cout << "skin load " << name << std::endl;
}

void Player::loadSkin(sf::Packet& packet){
	packet >> defaultSkin;
	if (!defaultSkin) {
		std::cout << "load not default skin\n";
		std::uint32_t size;
		packet >> size;
		const auto* data = static_cast<const std::uint8_t*>(packet.getData());
		const std::size_t position = packet.getReadPosition();

		sf::Image image;
		if (image.loadFromMemory(data + position, size)) {
			skin.loadFromImage(image);
			image.saveToFile("assets/skins/" + name.toAnsiString() + ".png");
			std::cout << "save skin\n";
		}
		else std::cout << "error load from memory\n";
	}
	else {
		std::cout << "load default skin\n";
		skin.loadFromFile("assets/defaultSkin.png");
	}
}

bool Player::Move()
{
	sf::Vector2f offset = { 0,0 };

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) offset.y -= 5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) offset.y += 5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) offset.x -= 5;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) offset.x += 5;

	setPosition(position + offset);

	return (offset.x != 0 || offset.y != 0);
}

void Player::setPosition(sf::Vector2f np){
	position = np;
	shape.setPosition(position);
	nameText.setPosition(position);
	playerView.setCenter(position);
}

void Player::Draw(sf::RenderTarget& window){
	window.draw(shape);
	window.draw(nameText);
}
