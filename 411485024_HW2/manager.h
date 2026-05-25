#ifndef MANAGER_H
#define MANAGER_H

#include <vector>
#include "poker.h"
#include "player.h"
#include "checker.h"

class manager{
private:
	std::vector<poker> fullDeck; //52張牌
	std::vector<player> players; //玩家陣列
	int playerCount; //總人數
	int totalRounds; //總輪數
	int currentRound; //目前輪
	int starterIdx; //誰先出

	void initFullDeck(); //產生52張
	void shuffleDeck(); //洗牌
	void dealCards(); //發牌

	int currentPlayerIdx;//目前player
	int passCount;//pass人數
	int lastPlayIdx;//上一位出牌

	bool playTurn();

	std::vector<poker> tableCards;
	PlayData tablePlay;
	bool isFirstTurn;

	std::vector<int> lastRoundRanks;

	std::vector<bool> hasPassed;

	void updateAndShowScores();

	void showFinalRanking();

public:
	manager(int playerNum, int rounds);

	void startNewRound();

	void runGame();
};

#endif // MANAGER_H
