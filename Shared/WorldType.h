#pragma once

enum class WorldType {
	above, neAbove
};

inline sf::Packet& operator<<(sf::Packet& packet, WorldType type) {
    return packet << static_cast<std::int32_t>(type);
}

inline sf::Packet& operator>>(sf::Packet& packet, WorldType& type) {
    std::int32_t value{};

    if (packet >> value) {
        type = static_cast<WorldType>(value);
    }

    return packet;
}