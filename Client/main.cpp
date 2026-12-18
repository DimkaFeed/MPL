#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

#include <Shared/Network/PacketType.h>

#include "Player.h"

Player* getPlayerByName(std::vector<std::unique_ptr<Player>>& players, const sf::String& name) {
	for (auto& player : players) {
		if (player->getName() == name) return player.get();
	}
	std::cerr << "ERROR FIND PLAYER " << name << std::endl;
	return nullptr;
}

int main() {
	std::cout << "Try connect\n";

	sf::TcpSocket socket;
	sf::Socket::Status status = socket.connect({ 127,0,0,1 }, 6767);
	sf::Packet packet;
	PacketType packetType;

	if (status != sf::Socket::Status::Done) {
		std::cerr << "NO CONNECT\n";
		return -1;
	}

	std::cout << "Connected!\n";

	sf::String name;
	while (true) {
		std::cout << "write name: ";
		std::cin >> name;
		std::cout << std::endl;
		packet.clear();
		packet << PacketType::login << name;	
		status = socket.send(packet);
		outStatus(status);

		packet.clear();
		status = socket.receive(packet);

		outStatus(status);

		packet >> packetType;
		
		if (packetType == PacketType::loginOk) {
			std::cout << "LOGIN OK\n";
			break;
		}
		else if (packetType == PacketType::loginNo) {
			std::cout << "LONIG ERROR\n";
		}
	}
	socket.setBlocking(false);

	//////// WINDOW DATA ////////

	sf::RenderWindow window(sf::VideoMode({800, 600}), L"Game");

	sf::Time accumulator;
	sf::Time tick = sf::seconds(1.f / 50.f);
	sf::Clock clock;

	//////// GAME DATA ////////

	sf::Font font("assets/font.ttf");

	Player player(name, font);

	std::vector<std::unique_ptr<Player>> players;

	while (window.isOpen()) {

		//////// NETWORK WORK ////////

		packet.clear();
		if (socket.receive(packet) == sf::Socket::Status::Done) {
			packet >> packetType;

			switch (packetType) {
			case PacketType::receiveMessage: {
				sf::String name, message;
				packet >> name >> message;

				std::cout << name << ": " << message << std::endl;
				
				break;
			}
			case PacketType::PlayerList: {
				players.clear();

				size_t countPlayers;
				packet >> countPlayers;
				std::cout << "Player count from packet: " << countPlayers << std::endl;

				for (int i = 0; i < countPlayers; i++) {
					sf::Vector2f posNP = { 0,0 };
					sf::String nameNP;
					
					packet >> nameNP >> posNP.x >> posNP.y;

					auto newPlayer = std::make_unique<Player>(nameNP, font);
					newPlayer->setPosition(posNP);
					players.push_back(std::move(newPlayer));

					std::cout << "New Player: " << nameNP << "; " << posNP.x << " : " << posNP.y << std::endl;
				}

				std::cout << "Player count: " << players.size();

				break;
			}
			case PacketType::NewPlayer: {
				sf::String nameNP;
				packet >> nameNP;
				players.push_back(std::move(std::make_unique<Player>(nameNP, font)));
				break;
			}
			case PacketType::PlayerMove: {
				sf::String pName;
				sf::Vector2f pNewPos;
				packet >> pName >> pNewPos.x >> pNewPos.y;

				Player* otherPlayer = getPlayerByName(players, pName);
				if (otherPlayer) otherPlayer->setPosition(pNewPos);

				break;
			}
			}

		}

		//////// TICK WORK ////////
		accumulator += clock.restart();
		while (accumulator >= tick) {
			accumulator -= tick;
			//std::cout << "TICK UPDATE\n";

			if (!window.hasFocus()) continue;

			if (player.Move()) {
				packet.clear();
				packet << PacketType::Move << player.getPosition().x << player.getPosition().y;
				socket.send(packet);
			}
		}

		//////// WINDOW WORK ////////
		//std::cout << "WINDOW EVENT\n";
		while (auto e = window.pollEvent()) {
			if (e->is<sf::Event::Closed>()) {
				window.close();
			}
		}

		//std::cout << "WINDOW DRAW\n";
		window.clear();

		if(!players.empty()) for (auto& player : players) player->Draw(window);

		player.Draw(window);

		window.display();
	}
}