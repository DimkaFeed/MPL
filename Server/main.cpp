#include <SFML/Network.hpp>
#include <iostream>

#include <vector>
#include <memory>

#include "PlayerData.h"
#include <Shared/Network/PacketType.h>

#include <Engine/worlds/above/aboveWorld.h>

void sendAllPlayersMessages(std::vector<std::unique_ptr<PlayerData>>& players, sf::String sender, sf::Packet& packet) {
	for (auto& player : players) {
		if (player->getName() != sender) {
			player->socket->send(packet);
		}
	}
}

int main() {
	sf::TcpListener listener;
	sf::SocketSelector selector;
	sf::Socket::Status status;

	if (listener.listen(6767) != sf::Socket::Status::Done) {
		std::cerr << "No open listen\n";
		return -1;
	}
	selector.add(listener);

	std::vector<std::unique_ptr<sf::TcpSocket>> sockets;
	std::vector<std::unique_ptr<PlayerData>> players;

	AboveWorld world;
	//world.GenerateIslands({ 100, 100 });
	//world.GenerateCircleWorld({ 100, 100 });
	world.GeneratePerlinWorld({ 250, 250 });

	while (true) {
		//std::cout << "waiting\n";
		bool ready = selector.wait();
		//std::cout << "wait result: " << ready << '\n';

		if (!ready) continue;


		if (selector.isReady(listener)) {
			std::cout << "Listener ready\n";

			auto socket = std::make_unique<sf::TcpSocket>();

			auto status = listener.accept(*socket);

			std::cout << "Accept status: " << static_cast<int>(status) << '\n';

			if (status == sf::Socket::Status::Done) {
				socket->setBlocking(false);

				sockets.push_back(std::move(socket));
				selector.add(*sockets.back());

				std::cout << "Added socket: "
					<< selector.isReady(*sockets.back()) << '\n';

				std::cout << "New connection; "
					<< sockets.size() << '\n';
			}
		}

		//////// NO LOGINED ////////
		for (int i = 0; i < sockets.size();) {
			auto& socket = sockets[i];
				
			sf::Packet packet;
			status = socket->receive(packet);
			
			if(status == sf::Socket::Status::Done){

				sf::Packet responsePacket;

				PacketType pt;

				packet >> pt;

				if (pt == PacketType::login) {
					std::cout << "socket try login\n";

					sf::String name;
					packet >> name;
					bool occupied = false;
					bool rejoin = false;

					for (auto& p : players) {
						if (p->getName() == name) {
							if (p->connected) {
								occupied = true;
								break;
							}
							else {
								rejoin = true;
								p->socket = std::move(socket);
								p->connected = true;
								sockets.erase(sockets.begin() + i);

								break;
							}
						}
					}
					if (!rejoin) {
						if (occupied) {
							responsePacket << static_cast<int>(PacketType::loginNo);
							socket->send(responsePacket);
							std::cout << "login no\n";
						}
						else {
							responsePacket << static_cast<int>(PacketType::loginOk);
							socket->send(responsePacket);

							responsePacket.clear();
							responsePacket << PacketType::PlayerList << players.size();
							for (auto& player : players) {
								responsePacket << player->getName() << player->position.x << player->position.y;
							}
							socket->send(responsePacket);

							world.SendWorld(socket.get());

							auto newPlayer = std::make_unique<PlayerData>(name, std::move(sockets[i]));
							players.push_back(std::move(newPlayer));

							sockets.erase(sockets.begin() + i);
							
							responsePacket.clear();
							responsePacket << PacketType::NewPlayer << name;
							sendAllPlayersMessages(players, name, responsePacket);


							std::cout << "login ok\n";

							continue;
						}
					} else continue;
				}
			}
			else if (status == sf::Socket::Status::Disconnected) {
				selector.remove(*sockets[i]);
				sockets.erase(sockets.begin() + i);
				std::cout << "Socket disconnect\n";
				continue;
			}
			i++;
		}

		//////// LOGINED PLAYERS ////////
		for (int i = 0; i < players.size();) {
			auto& player = players[i];

			if (selector.isReady(*player->socket) && player->connected) {
				sf::Packet packet;
				sf::Packet responsePacket;

				status = player->socket->receive(packet);

				if (status == sf::Socket::Status::Disconnected) {
					selector.remove(*players[i]->socket);
					player->connected = false;
					continue;
				}

				PacketType packetType;;
				packet >> packetType;

				switch (packetType) {
				case PacketType::ping: {
					responsePacket.clear();
					responsePacket << PacketType::pong;
					player->socket->send(responsePacket);

					break;
				}
				case PacketType::ChatMessage: {
					sf::String message;
					packet >> message;
					std::cout << "new message: " << player->getName() << ": " << message << std::endl;
					responsePacket << static_cast<int>(PacketType::receiveMessage) << player->getName() << message;
					sendAllPlayersMessages(players, player->getName(), responsePacket);
				
					break;
				}
				case PacketType::Move: {
					sf::Vector2f newPos = { 0,0 };
					packet >> newPos.x >> newPos.y;
					player->position = newPos;
				
					responsePacket.clear();
					responsePacket << PacketType::PlayerMove << player->getName() << newPos.x << newPos.y;
					sendAllPlayersMessages(players, player->getName(), responsePacket);

					break;
				}
				case PacketType::requestSkin: {
					responsePacket.clear();
					
					sf::String name;
					packet >> name;
					std::string filePath = "assets/skins/" + name.toAnsiString() + ".png";
					
					responsePacket << PacketType::getSkin << name;

					sf::Image image;
					if (image.loadFromFile(filePath)) {
						responsePacket << false;
						auto imageData = image.saveToMemory("png");
						responsePacket << static_cast<std::uint32_t>(imageData->size());
						responsePacket.append(imageData->data(), imageData->size());
					}
					else responsePacket << true;
					player->socket->send(responsePacket);

					break;
				}
				}
			}

			i++;
		}
	}
}
