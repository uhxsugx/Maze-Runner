#include<SFML/Graphics.hpp>
#include "map.h"
#include <iostream>
using namespace std;
using namespace sf;
int playerX, playerY, playerHealth;
float playerSpeed;
float player_size = 25.0;

void initializePlayer()
{
	playerX = 30;
	playerY = 30;
	playerHealth = 100;
	playerSpeed = 5.0;
}


void drawPlayer(RenderWindow & window)
{
	RectangleShape playerTexture({player_size, player_size});
	float width =static_cast<float> (playerTexture.getSize().x);
	float length =static_cast<float> (playerTexture.getSize().y);
//	playerTexture.setFillColor(Color::Green);
//	playerTexture.setOutlineColor(Color::White);
//	playerTexture.setOutlineThickness(1.f);
	playerTexture.setPosition(Vector2f(playerX, playerY));

	static Texture backgroundTexture;
	if(!backgroundTexture.loadFromFile("data/images/p1.png"))
	return;
	playerTexture.setTexture(&backgroundTexture);

	window.draw(playerTexture);
}
using namespace Keyboard;
void movePlayer(int windowWidth,int windowHeight, int &player1X, int &player1Y)
{
	
	if (isKeyPressed(Key::D))
	{
		if (playerX + playerSpeed <= (windowWidth-player_size) &&
			!mazeCollision(playerX + playerSpeed, playerY, player_size, player_size))
		{
			playerX += playerSpeed;
		}
	}
	if(isKeyPressed(Key::A))
	{
		if (playerX - playerSpeed >= 0 &&
			!mazeCollision(playerX - playerSpeed, playerY, player_size, player_size))
		{
			playerX -= playerSpeed;
		}
	}
	if (isKeyPressed(Key::W))
	{
		if (playerY - playerSpeed >= 0 &&
			!mazeCollision(playerX, playerY - playerSpeed, player_size, player_size))
		{
			playerY -= playerSpeed;
		}
	}
	if (isKeyPressed(Key::S))
	{
		if (playerY + playerSpeed <= (windowHeight-player_size) &&
			!mazeCollision(playerX, playerY + playerSpeed, player_size, player_size))
		{
			playerY += playerSpeed;
		}
	}
	player1X = playerX;
	player1Y = playerY;
	
}

int takeDamage(int damage)
{
	if (playerHealth <= 0 || damage <= 0)
	{
		return playerHealth;
	}
	playerHealth -= damage;

	if (playerHealth < 0)
	{
		playerHealth = 0;
	}

	if(playerHealth > 100)
	{
		playerHealth = 100;
	}

	return playerHealth;
}
void DrawHealthBar(RenderWindow & w)
{
	RectangleShape healthBack;

	healthBack.setSize(Vector2f(200.f, 20.f));
	healthBack.setPosition(Vector2f(20.f, 20.f));
	healthBack.setFillColor(Color(80, 80, 80));

	w.draw(healthBack);
	RectangleShape currenthealth;

	float healthwidth = 200.f * playerHealth / 100.f;
	currenthealth.setSize(Vector2f(healthwidth, 20.f));
	currenthealth.setPosition(Vector2f(20.f, 20.f));
	currenthealth.setFillColor(Color::Green);

	w.draw(currenthealth);
}
