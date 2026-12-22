#include "Animator.h"

void Animator::init(const std::string& filePath, sf::Vector2u frameSize)
{
	this->frameSize = frameSize;

	AnimationTextures.loadFromFile(filePath);

	frameRect = sf::IntRect(
		{ 0, 0 },
		{ static_cast<int>(frameSize.x), static_cast<int>(frameSize.y) }
	);
}
void Animator::init(const sf::Texture& texture, sf::Vector2u frameSize){
	this->frameSize = frameSize;
	AnimationTextures = texture;

	frameRect = sf::IntRect(
		{ 0, 0 },
		{ static_cast<int>(frameSize.x), static_cast<int>(frameSize.y) }
	);
}

void Animator::AddAnimation(
	const std::string& name,
	int numAnim,
	int frames,
	sf::Time delay)
{
	animations.push_back({
		name,
		numAnim,
		frames,
		0,
		delay
		});
}

void Animator::StartAnimation(const std::string& name)
{
	for (int i = 0; i < static_cast<int>(animations.size()); i++)
	{
		if (animations[i].name == name)
		{
			if (currentAnimation == i)
				return;

			currentAnimation = i;
			animations[i].currentFrame = 0;

			clock.restart();
			time = sf::Time::Zero;

			return;
		}
	}
}

void Animator::PlayAnimation(sf::Sprite& sprite)
{
	if (currentAnimation == -1 || animations.empty())
		return;

	Animation& animation = animations[currentAnimation];

	time += clock.restart();

	if (animation.delay <= time)
	{
		time -= animation.delay;

		animation.currentFrame++;

		if (animation.currentFrame >= animation.framesNum)
			animation.currentFrame = 0;
	}

	frameRect.position = {
		animation.currentFrame * static_cast<int>(frameSize.x),
		animation.animationNum * static_cast<int>(frameSize.y)
	};

	sprite.setTextureRect(frameRect);
}