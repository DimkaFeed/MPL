#include <SFML/Network.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>

#include <Shared/WorldType.h>
#include <Shared/Network/PacketType.h>

#include <Engine/worlds/above/aboveWorld.h>

#include <Engine/RenderQueue.h>

#include "Player.h"

Player* getPlayerByName(std::vector<std::unique_ptr<Player>>& players, const sf::String& name) {
	for (auto& player : players) {
		if (player->getName() == name) return player.get();
	}
	std::cerr << "ERROR FIND PLAYER " << name << std::endl;
	return nullptr;
}

void LoadAllSkins(std::vector<std::unique_ptr<Player>>& players, sf::TcpSocket* socket) {
	for (auto& player : players) {
		if (!player->skinIsLoaded()) {
			sf::Packet packet;
			packet << PacketType::requestSkin << player->getName();
			socket->send(packet);
		}
	}
}

int main() {
	std::string serverIP = "127.0.0.1";
	std::string portSTR = "6767";
	unsigned short port = 6767;


	std::ifstream file("assets/servers.cfg");
	if (file.is_open()) {
		std::getline(file, serverIP);
		std::getline(file, portSTR);
	}
	else {
		std::cerr << "no found server file\n";
	}
	port = static_cast<unsigned short>(std::stoul(portSTR));

	std::cout << "Try connect " << serverIP << ":" << portSTR << std::endl;
	sf::IpAddress ipAddress = sf::IpAddress::resolve(serverIP).value();

	sf::TcpSocket socket;
	sf::Socket::Status status = socket.connect(ipAddress, port);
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

	const sf::Vector2u gameSize(426, 240);

	sf::RenderWindow window(sf::VideoMode({ 800, 450 }), L"Game");
	window.setVerticalSyncEnabled(true);
	window.setFramerateLimit(50);

	sf::Time accumulator;
	sf::Time tick = sf::seconds(1.f / 50.f);
	sf::Clock clock;

	sf::RenderTexture renderTexture;
	renderTexture.resize(gameSize);
	sf::Sprite renderSprite(renderTexture.getTexture());

	sf::View view;
	view.setSize((sf::Vector2f)gameSize);
	view.setCenter({ (float)gameSize.x / 2, (float)gameSize.y /2 });

	auto resizeRenderSprite = [&]() -> void {
		sf::Vector2u windowSize = window.getSize();
		float aspect = (float)gameSize.x / (float)gameSize.y;
		float windowAspect = (float)windowSize.x / (float)windowSize.y;

		sf::Vector2f viewSize = { 1, 1 };
		sf::Vector2f viewPos = { 0,0 };

		if (windowAspect > aspect) {
			viewSize.x = aspect / windowAspect;
			viewPos.x = (1.f - viewSize.x) / 2.f;
		}
		else {
			viewSize.y = windowAspect / aspect;
			viewPos.y = (1.f - viewSize.y) / 2.f;
		}
		view.setViewport({
			{viewPos.x, viewPos.y},
			{viewSize.x, viewSize.y}
			});
		window.setView(view);
		};

	resizeRenderSprite();

	//////// GAME DATA ////////

	sf::View interfaceView;
	interfaceView.setSize((sf::Vector2f)gameSize);
	interfaceView.setCenter({ (float)gameSize.x / 2, (float)gameSize.y / 2 });

	sf::Font font("assets/font.ttf");
	font.setSmooth(false);

	sf::Text pingText(font);
	pingText.setCharacterSize(8);
	pingText.setFillColor(sf::Color::Green);
	pingText.setString("0");
	sf::Clock pingClock;
	sf::Clock pingAccumulatorClock;
	sf::Time accumulatorPing;
	sf::Time ping;
	
	bool pingReceive = true;

	Player player(name, font);
	renderTexture.setView(player.getView());
	player.Move();

	std::vector<std::unique_ptr<Player>> players;

	AboveWorld world;

	RenderQueue renderEque;

	packet.clear();
	packet << PacketType::requestSkin << name;
	socket.send(packet);

	while (window.isOpen()) {

		//////// NETWORK WORK ////////

		packet.clear();
		status = socket.receive(packet);
		if (status == sf::Socket::Status::Done) {
			packet >> packetType;

			switch (packetType) {
			case PacketType::pong: {
				ping = pingClock.restart();
				pingReceive = true;
				
				//std::cout << "ping: " << ping.asMilliseconds() << std::endl;

				pingText.setString(std::to_string(ping.asMilliseconds()));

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
				
					LoadAllSkins(players, &socket);
				}

				std::cout << "Player count: " << players.size() << std::endl;

				break;
			}
			case PacketType::getWorld: {
				std::cout << "Get world\n";
				WorldType worldType;
				packet >> worldType;
				if(worldType == WorldType::above) world.GetWorld(packet);

				renderEque.Add(world.getSprites());
				renderEque.Sort();

				//world.outMap();
				break;
			}
			case PacketType::NewPlayer: {
				sf::String nameNP;
				packet >> nameNP;
				auto newPlayer = std::make_unique<Player>(nameNP, font);
				newPlayer->requestSkin(socket);
				players.push_back(std::move(newPlayer));
				break;
			}
			case PacketType::PlayerMove: {
				sf::String pName;
				sf::Vector2f pNewPos;
				packet >> pName >> pNewPos.x >> pNewPos.y;

				Player* otherPlayer = getPlayerByName(players, pName);
				if (otherPlayer) {
					otherPlayer->setPosition(pNewPos);
					renderEque.Sort(*otherPlayer->GetSprite());
				}
				break;
			}
			case PacketType::getSkin: {
				sf::String skinName;
				packet >> skinName;
				std::cout << "get skin " << skinName << std::endl;

				if (skinName == player.getName()) {
					std::cout << "load my skin\n";
					player.loadSkin(packet);
					renderEque.Add(*player.GetSprite());
				}
				else {
					std::cout << "load other skin\n";
					auto playerSkin = getPlayerByName(players, skinName);
					playerSkin->loadSkin(packet);
					renderEque.Add(*playerSkin->GetSprite());
				}
				renderEque.Sort();
				break;
			}
			}

		}
		else if (status == sf::Socket::Status::Disconnected) {
			std::cerr << "disconnect\n";
			return -1;
		}
		else if (status == sf::Socket::Status::Partial) {
			std::cout << "packet partial\n";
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

				renderEque.Sort(*player.GetSprite());

				//std::cout << "PlayerPos: " << player.getPosition().x << " " << player.getPosition().y << std::endl;
			}
		}

		accumulatorPing += pingClock.restart();
		if (accumulatorPing >= sf::seconds(1)) {
			if (pingReceive) {
				pingClock.reset();
				packet.clear();
				packet << PacketType::ping;
				socket.send(packet);
				pingReceive = false;
			}
			accumulatorPing -= sf::seconds(1);
		}

		//////// WINDOW WORK ////////
		//std::cout << "WINDOW EVENT\n";
		while (auto e = window.pollEvent()) {
			if (e->is<sf::Event::Closed>()) window.close();
			else if (e->is<sf::Event::Resized>()) resizeRenderSprite();
			
		}

		//std::cout << "WINDOW DRAW\n";
		renderTexture.clear(sf::Color(155, 155, 255));

		renderTexture.setView(player.getView());
		world.Draw(renderTexture);
		/*if (!players.empty()) for (auto& player : players) {
			player->Draw(renderTexture);
			player->UpdateAnimation();
		}
		player.Draw(renderTexture);*/

		renderEque.Draw(renderTexture);

		renderTexture.setView(interfaceView);
		renderTexture.draw(pingText);

		renderTexture.display();
		////////
		window.clear();
		window.draw(renderSprite);
		window.display();
	}
}