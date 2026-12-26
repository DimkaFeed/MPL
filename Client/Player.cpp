#include "Player.h"

Player::Player(const sf::String& n, sf::Font& font) : name(n), nameText(font) {
	nameText.setCharacterSize(8);
	nameText.setLetterSpacing(2);
	nameText.setString(name);
	nameText.setFillColor(sf::Color::Magenta);
	nameText.setOrigin({nameText.getLocalBounds().size.x / 2, 32});

	playerView.setSize({ 426, 240 });

	animator.AddAnimation("WorthBottom", 0, 1, sf::seconds(1));
	animator.AddAnimation("WorthTop", 1, 1, sf::seconds(1));
	animator.AddAnimation("WorthRight", 2, 1, sf::seconds(1));
	animator.AddAnimation("WorthLeft", 3, 1, sf::seconds(1));
	
	animator.AddAnimation("WalkingBottom", 4, 4, sf::milliseconds(100));
	animator.AddAnimation("WalkingTop", 5, 4, sf::milliseconds(100));
	animator.AddAnimation("WalkingRight", 6, 4, sf::milliseconds(100));
	animator.AddAnimation("WalkingLeft", 7, 4, sf::milliseconds(100));

	animator.StartAnimation("WorthBottom");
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

	animator.init(skin, {32, 32});
	shape.emplace(animator.GetTexture());

	shape->setOrigin({ 16, 32 });

	std::cout << "Skin size: " << skin.getSize().x << " " << skin.getSize().y << std::endl;
	std::cout << "Animator texture size: " 
		<< animator.GetTexture().getSize().x << " " 
		<< animator.GetTexture().getSize().y << std::endl;
}

bool Player::Move()
{
	sf::Vector2f offset = { 0,0 };

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
		offset.y -= 5;
		direction = Direction::top;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
		offset.x -= 5;
		direction = Direction::left;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
		offset.x += 5;
		direction = Direction::right;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
		offset.y += 5;
		direction = Direction::bottom;
	}
	setPosition(position + offset);

	return (offset.x != 0 || offset.y != 0);
}

void Player::setPosition(sf::Vector2f np){
	if (!shape) return;

	sf::Vector2f offset = np - position;
	bool isMove = (offset.x != 0 || offset.y != 0);
	if (isMove) {
		movementClock.restart();

		if (offset.y > 0) direction = Direction::bottom;
		else if (offset.y < 0) direction = Direction::top;
		else if (offset.x > 0) direction = Direction::right;
		else if (offset.x < 0) direction = Direction::left;
	}

	UpdateAnimation();

	position = np;
	shape->setPosition(position);
	nameText.setPosition(position);
	playerView.setCenter(position);
}

void Player::UpdateAnimation() {
	bool moving = movementClock.getElapsedTime() < sf::milliseconds(75);

	if (moving) {
		switch (direction) {
		case Direction::top:    animator.StartAnimation("WalkingTop"); break;
		case Direction::right:  animator.StartAnimation("WalkingRight"); break;
		case Direction::bottom: animator.StartAnimation("WalkingBottom"); break;
		case Direction::left:   animator.StartAnimation("WalkingLeft"); break;
		}
	}
	else {
		switch (direction) {
		case Direction::top:    animator.StartAnimation("WorthTop"); break;
		case Direction::right:  animator.StartAnimation("WorthRight"); break;
		case Direction::bottom: animator.StartAnimation("WorthBottom"); break;
		case Direction::left:   animator.StartAnimation("WorthLeft"); break;
		}
	}
	if (shape) {
		animator.PlayAnimation(*shape);
	}
}

void Player::Draw(sf::RenderTarget& window) {
	if (shape) {
		animator.PlayAnimation(*shape);
		window.draw(*shape);
	}
	else std::cout << "Player shape is null\n";
	window.draw(nameText);
}
