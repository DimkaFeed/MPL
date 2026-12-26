#pragma once

enum class TileType {
	Empty, 
    Ocean,
    Water, 
    Sand, 
    Grass,
    Mountain
};
enum class ObjectType {
    Tree
};

inline sf::Packet& operator<<(sf::Packet& packet, TileType type) {
    return packet << static_cast<std::uint8_t>(type);
}

inline sf::Packet& operator>>(sf::Packet& packet, TileType& type) {
    std::uint8_t value{};

    if (packet >> value) {
        type = static_cast<TileType>(value);
    }

    return packet;
}

inline sf::Packet& operator<<(sf::Packet& packet, ObjectType type) {
    return packet << static_cast<std::uint8_t>(type);
}

inline sf::Packet& operator>>(sf::Packet& packet, ObjectType& type) {
    std::uint8_t value{};

    if (packet >> value) {
        type = static_cast<ObjectType>(value);
    }

    return packet;
}