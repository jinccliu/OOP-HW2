#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <string>
#include "poker.h"

class player{
private:
	int id;
	std::vector<poker> hand;
	int score;

public:
	player(int playerID);

	//動作
	void addCard(poker p);
	void clearHand();
	void sortHand();
	void showHand();

	//判定
	bool hasClub3();
	int getHandSize();
	int getScore();
	void addScore(int points);

	//出牌
	poker getCard(int index);
	void removeCard(int index);

	//處理多張牌問題
	int getId();
	std::vector<poker> getSelectCards(std::vector<int> indices);
	void removeCards(std::vector<int> indices);
};

#endif
