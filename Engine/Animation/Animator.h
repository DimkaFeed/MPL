#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Animator {
public:
	struct Animation {
		std::string name;

		int animationNum;
		int framesNum;
		int currentFrame;
		
		sf::Time delay;
	};

	const sf::Texture& GetTexture() const {
		return AnimationTextures;
	}

	void init(const std::string& filePath, sf::Vector2u frameSize);
	void init(const sf::Texture& texture, sf::Vector2u frameSize);
	void AddAnimation(const std::string& name, int numAnim, int frames, sf::Time delay);

	void StartAnimation(const std::string& name);
	void PlayAnimation(sf::Sprite& sprite);

private:
	sf::Texture AnimationTextures;
	sf::Vector2u frameSize;
	std::vector<Animation> animations;

	sf::Clock clock;
	sf::Time time;

	int currentAnimation = -1;
	sf::IntRect frameRect;
};