#include "TileMap.h"

Tile::Tile(
	const std::string& n,
	sf::Vector2u s,
	unsigned int num,
	sf::Vector2i pos,
	sf::Vector2i offset
)
	: name(n), size(s)
{
	for (unsigned int i = 0; i < num; ++i) {
		positions.push_back({
			static_cast<unsigned int>(pos.x + offset.x * static_cast<int>(i)),
			static_cast<unsigned int>(pos.y + offset.y * static_cast<int>(i))
			});
	}
}

TilePalette::TilePalette(const std::string& filePath)
{
	tilemap.loadFromFile(filePath);
}

void TilePalette::AddTile(const Tile& tile)
{
	tiles.push_back(tile);
}

sf::IntRect TilePalette::GetRectByName(const std::string& name) const
{
	for (const auto& tile : tiles) {
		if (tile.name != name)
			continue;

		if (tile.positions.empty())
			return sf::IntRect({ 0, 0 }, { 1, 1 });

		int num = MyRandom(0, static_cast<int>(tile.positions.size()) - 1);

		return sf::IntRect(
			{
				static_cast<int>(tile.positions[num].x),
				static_cast<int>(tile.positions[num].y)
			},
			{
				static_cast<int>(tile.size.x),
				static_cast<int>(tile.size.y)
			}
		);
	}

	return sf::IntRect({ 0, 0 }, { 1, 1 });
}

sf::IntRect TilePalette::GetRectByName(const std::string& name, int variant) const
{
	for (const auto& tile : tiles) {
		if (tile.name != name)
			continue;

		if (variant < 0 || variant >= static_cast<int>(tile.positions.size()))
			return sf::IntRect({ 0, 0 }, { 1, 1 });

		return sf::IntRect(
			{
				static_cast<int>(tile.positions[variant].x),
				static_cast<int>(tile.positions[variant].y)
			},
			{
				static_cast<int>(tile.size.x),
				static_cast<int>(tile.size.y)
			}
		);
	}

	return sf::IntRect({ 0, 0 }, { 1, 1 });
}

TileGrid::TileGrid(sf::Vector2u CS, sf::Vector2u GS)
	: cellSize(CS)
{
	ResizeGrid(GS);
}

bool TileGrid::IsValidPosition(sf::Vector2i position) const
{
	return position.x >= 0 &&
		position.y >= 0 &&
		position.x < static_cast<int>(gridSize.x) &&
		position.y < static_cast<int>(gridSize.y);
}

bool TileGrid::IsValidLayout(unsigned int layoutNum) const
{
	return layoutNum < layouts.size();
}

int TileGrid::FindLayout(const std::string& name) const
{
	for (unsigned int i = 0; i < layouts.size(); ++i) {
		if (layouts[i].name == name)
			return static_cast<int>(i);
	}

	return -1;
}

void TileGrid::NewLayout(const std::string& name)
{
	if (FindLayout(name) != -1)
		return;

	Layout layout(name);
	layout.tiles.resize(gridSize.x * gridSize.y);

	layouts.push_back(std::move(layout));

	if (layouts.size() == 1) {
		currentLayout = name;
		currentLayoutNum = 0;
	}
}

void TileGrid::SetLayout(const std::string& name)
{
	int layoutNum = FindLayout(name);

	if (layoutNum == -1)
		return;

	currentLayout = name;
	currentLayoutNum = static_cast<unsigned int>(layoutNum);
}

void TileGrid::ResizeGrid(sf::Vector2u newSize)
{
	gridSize = newSize;

	std::size_t tileCount = static_cast<std::size_t>(gridSize.x) * gridSize.y;

	for (auto& layout : layouts)
		layout.tiles.resize(tileCount);
}

void TileGrid::ResizeCell(sf::Vector2u newSize)
{
	cellSize = newSize;
}

void TileGrid::Clear()
{
	if (!IsValidLayout(currentLayoutNum))
		return;

	for (auto& t : layouts[currentLayoutNum].tiles) {
		t.name.clear();
		t.rect = sf::IntRect({ 0, 0 }, { 0, 0 });
	}
}

void TileGrid::Clear(const std::string& name)
{
	if (!IsValidLayout(currentLayoutNum))
		return;

	for (auto& t : layouts[currentLayoutNum].tiles) {
		if (t.name != name)
			continue;

		t.name.clear();
		t.rect = sf::IntRect({ 0, 0 }, { 0, 0 });
	}
}

void TileGrid::SetTile(sf::Vector2i position, const std::string& name)
{
	if (!IsValidLayout(currentLayoutNum))
		return;

	if (!IsValidPosition(position))
		return;

	std::size_t index =
		static_cast<std::size_t>(position.y) * gridSize.x +
		static_cast<std::size_t>(position.x);

	layouts[currentLayoutNum].tiles[index].name = name;
}

void TileGrid::FillRect(sf::IntRect rect, const std::string& name)
{
	for (int y = rect.position.y; y < rect.position.y + rect.size.y; ++y) {
		for (int x = rect.position.x; x < rect.position.x + rect.size.x; ++x) {
			SetTile({ x, y }, name);
		}
	}
}

TileGrid::GridTile TileGrid::GetTile(sf::Vector2i position) const
{
	return GetTile(position, currentLayoutNum);
}

TileGrid::GridTile TileGrid::GetTile(sf::Vector2i position, unsigned int layoutNum) const
{
	if (!IsValidLayout(layoutNum))
		return {};

	if (!IsValidPosition(position))
		return {};

	std::size_t index =
		static_cast<std::size_t>(position.y) * gridSize.x +
		static_cast<std::size_t>(position.x);

	return layouts[layoutNum].tiles[index];
}

void TileGrid::SetTilesRect(const TilePalette& palette){
	for (auto& layout : layouts) {
		for (auto& t : layout.tiles) {
			t.rect = palette.GetRectByName(t.name);
		}
	}
}

void TileGrid::SetTilesRect(const TilePalette& palette, const std::string& name)
{
	for (auto& layout : layouts) {
		for (auto& t : layout.tiles) {
			if (t.name != name)
				continue;

			t.rect = palette.GetRectByName(name);
		}
	}
}

void TileGrid::SetTilesRect(const TilePalette& palette, const std::string& name, int variant)
{
	for (auto& layout : layouts) {
		for (auto& t : layout.tiles) {
			if (t.name != name)
				continue;

			t.rect = palette.GetRectByName(name, variant);
		}
	}
}

void TileGrid::DrawOnTexture(sf::RenderTexture& texture, const TilePalette& palette) const
{
	sf::Sprite tile(palette.GetTexture());

	for (unsigned int layoutNum = 0; layoutNum < layouts.size(); ++layoutNum) {
		const auto& layout = layouts[layoutNum];

		if (!layout.active)
			continue;

		for (unsigned int y = 0; y < gridSize.y; ++y) {
			for (unsigned int x = 0; x < gridSize.x; ++x) {
				const GridTile& gridtile =
					layout.tiles[static_cast<std::size_t>(y) * gridSize.x + x];

				if (gridtile.name.empty())
					continue;

				tile.setTextureRect(gridtile.rect);

				tile.setPosition({
					static_cast<float>(x * cellSize.x),
					static_cast<float>(y * cellSize.y)
					});

				texture.draw(tile);
			}
		}
	}
}

void TileGrid::DrawOnTexture(sf::RenderTexture& texture, const TilePalette& palette, const std::string& name) const
{
	sf::Sprite tile(palette.GetTexture());

	for (unsigned int layoutNum = 0; layoutNum < layouts.size(); ++layoutNum) {
		const auto& layout = layouts[layoutNum];

		if (!layout.active)
			continue;

		for (unsigned int y = 0; y < gridSize.y; ++y) {
			for (unsigned int x = 0; x < gridSize.x; ++x) {
				const GridTile& gridtile =
					layout.tiles[static_cast<std::size_t>(y) * gridSize.x + x];

				if (gridtile.name != name)
					continue;

				tile.setTextureRect(gridtile.rect);

				tile.setPosition({
					static_cast<float>(x * cellSize.x),
					static_cast<float>(y * cellSize.y)
					});

				texture.draw(tile);
			}
		}
	}
}

void TileGrid::DrawOnTexture(sf::RenderTexture& texture, const TilePalette& palette, const std::vector<std::string>& names) const
{
	sf::Sprite tile(palette.GetTexture());

	for (unsigned int layoutNum = 0; layoutNum < layouts.size(); ++layoutNum) {
		const auto& layout = layouts[layoutNum];

		if (!layout.active)
			continue;

		for (unsigned int y = 0; y < gridSize.y; ++y) {
			for (unsigned int x = 0; x < gridSize.x; ++x) {
				const GridTile& gridtile =
					layout.tiles[static_cast<std::size_t>(y) * gridSize.x + x];

				bool found = false;

				for (const auto& name : names) {
					if (gridtile.name == name) {
						found = true;
						break;
					}
				}

				if (!found)
					continue;

				tile.setTextureRect(gridtile.rect);

				tile.setPosition({
					static_cast<float>(x * cellSize.x),
					static_cast<float>(y * cellSize.y)
					});

				texture.draw(tile);
			}
		}
	}
}
