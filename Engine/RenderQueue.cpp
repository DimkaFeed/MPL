#include "RenderQueue.h"

void RenderQueue::Add(const std::vector<sf::Sprite*>& sprites){
	this->sprites.insert(this->sprites.end(), sprites.begin(), sprites.end());
}

void RenderQueue::Sort(){
	std::sort(sprites.begin(), sprites.end(),
		[](const sf::Sprite* a, const sf::Sprite* b) {
			return a->getPosition().y < b->getPosition().y;
		});
}

void RenderQueue::Sort(sf::Sprite& sprite){
	auto it = std::find(sprites.begin(), sprites.end(), &sprite);

	if (it == sprites.end()) return;

	sprites.erase(it);

	auto newIt = std::lower_bound(
		sprites.begin(), sprites.end(), &sprite,
		[](const sf::Sprite* a, const sf::Sprite* b) {
			return a->getPosition().y < b->getPosition().y;
		}
	);

	sprites.insert(newIt, &sprite);
}

void RenderQueue::Draw(sf::RenderTarget& target){
	for (auto& sprite : sprites) {
		target.draw(*sprite);
	}
}
