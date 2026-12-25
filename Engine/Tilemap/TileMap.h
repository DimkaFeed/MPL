#pragma once

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

#include "../Random.h"

class Tile {
public:
	std::string name;
	sf::Vector2u size;

	std::vector<sf::Vector2u> positions;

	Tile(const std::string& n, sf::Vector2u s, const std::vector<sf::Vector2u>& p) :
		name(n), size(s), positions(p) {}

	Tile(const std::string& n, sf::Vector2u s, unsigned int num, sf::Vector2i pos, sf::Vector2i offset);
};

class TilePalette {
private:
	sf::Texture tilemap;
	std::vector<Tile> tiles;

public:
	TilePalette(const std::string& filePath);

	void AddTile(const Tile& tile);

	sf::Texture& GetTexture() { return tilemap; }
	const sf::Texture& GetTexture() const { return tilemap; }

	sf::IntRect GetRectByName(const std::string& name) const;
	sf::IntRect GetRectByName(const std::string& name, int variant) const;
};

class TileGrid {
public:
	struct GridTile {
		std::string name;
		sf::IntRect rect;
	};

	struct Layout {
		std::vector<GridTile> tiles;
		std::string name;
		bool active = true;

		Layout(const std::string& n) : name(n) {}
	};

private:
	sf::Vector2u cellSize;
	sf::Vector2u gridSize;

	std::string currentLayout;
	unsigned int currentLayoutNum = 0;

	std::vector<Layout> layouts;

	bool IsValidPosition(sf::Vector2i position) const;
	bool IsValidLayout(unsigned int layoutNum) const;
	int FindLayout(const std::string& name) const;

public:
	TileGrid() {};
	TileGrid(sf::Vector2u CS, sf::Vector2u GS);

	void NewLayout(const std::string& name);
	void SetLayout(const std::string& name);

	void ResizeGrid(sf::Vector2u newSize);
	void ResizeCell(sf::Vector2u newSize);

	void Clear();
	void Clear(const std::string& name);

	void SetTile(sf::Vector2i position, const std::string& name);
	void FillRect(sf::IntRect rect, const std::string& name);

	GridTile GetTile(sf::Vector2i position) const;
	GridTile GetTile(sf::Vector2i position, unsigned int layoutNum) const;

	void SetTilesRect(const TilePalette& palette);
	void SetTilesRect(const TilePalette& palette, const std::string& name);
	void SetTilesRect(const TilePalette& palette, const std::string& name, int variant);

	void DrawOnTexture(sf::RenderTexture& texture, const TilePalette& palette) const;
	void DrawOnTexture(sf::RenderTexture& texture, const TilePalette& palette, const std::string& name) const;
	void DrawOnTexture(sf::RenderTexture& texture, const TilePalette& palette, const std::vector<std::string>& names) const;
};