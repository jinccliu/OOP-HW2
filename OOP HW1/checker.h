#ifndef CHECKER_H
#define CHECKER_H

#include <vector>
#include "poker.h"

enum PlayType {//問題
	INVALID = 0,
	SINGLE = 1,
	PAIR = 2,
	STRAIGHT = 3,
	FULL_HOUSE = 4,
	FOUR_KIND = 5,
	STR_FLUSH = 6
};

struct PlayData {
	PlayType type;
	poker maxCard;
	int count;
};

class checker{
private:
	static bool isStraight(std::vector<poker>& cards);
	static bool isFlush(std::vector<poker>& cards);

public:
	static PlayData analyzePlay(std::vector<poker> cards);
	static bool isValidPlay(PlayData newPlay, PlayData tablePlay);
};

#endif
