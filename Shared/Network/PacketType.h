#pragma once

#include <SFML/Network.hpp>

enum class PacketType {
	Connect, Disconnect, Exit,

	login, loginOk, loginNo,

    NewPlayer, PlayerList,
    Move, PlayerMove,

	NameNo, NameOK,

	ChatMessage,
	receiveMessage
};

sf::Packet& operator<<(sf::Packet& packet, PacketType type) {
    return packet << static_cast<std::int32_t>(type);
}

sf::Packet& operator>>(sf::Packet& packet, PacketType& type) {
    std::int32_t value{};

    if (packet >> value) {
        type = static_cast<PacketType>(value);
    }

    return packet;
}

inline std::istream& operator>>(std::istream& is, sf::String& str) {
    std::string buffer;

    if (is >> buffer) {
        str = sf::String::fromUtf8(buffer.begin(), buffer.end());
    }

    return is;
}

inline std::ostream& operator<<(std::ostream& os, const sf::String& str) {
    auto utf8 = str.toUtf8();
    return os << std::string(utf8.begin(), utf8.end());
}

void outStatus(sf::Socket::Status status) {
    switch (status) {
    case sf::Socket::Status::Done: std::cout << "Status Done\n"; break;
    case sf::Socket::Status::NotReady: std::cout << "Status NotReady\n"; break;
    case sf::Socket::Status::Disconnected: std::cout << "Status Disconnected\n"; break;
    case sf::Socket::Status::Error: std::cout << "Status Error\n"; break;
    case sf::Socket::Status::Partial: std::cout << "Status Partial\n"; break;
    }
}