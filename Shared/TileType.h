#pragma once

enum class TileType {
	Empty, Grass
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