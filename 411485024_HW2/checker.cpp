#include "checker.h"
#include <algorithm>

using namespace std;

PlayData checker::analyzePlay(vector<poker> cards) {
	PlayData data;
	data.type = INVALID;
	data.count = cards.size();

	if (cards.empty() || (data.count != 1 && data.count != 2 && data.count != 5)) {
		return data;
	}

	sort(cards.begin(), cards.end());

	if (data.count == 1) {
		data.type = SINGLE;
		data.maxCard = cards[0];
		return data;
	}

	if (data.count == 2) {
		if (cards[0].getamount() == cards[1].getamount()) {
			data.type = PAIR;
			data.maxCard = cards[1];
		}
		return data;
	}

	if (data.count == 5) {
		bool flush = isFlush(cards);
		bool straight = isStraight(cards);

		if (flush && straight) {
			data.type = STR_FLUSH;
			data.maxCard = cards[4];
			return data;
		}

		if (cards[0].getamount() == cards[3].getamount()) {
			data.type = FOUR_KIND;
			data.maxCard = cards[0];
			return data;
		}

		if (cards[0].getamount() == cards[2].getamount() && cards[3].getamount() == cards[4].getamount()) {
			data.type = FULL_HOUSE;
			data.maxCard = cards[0];
			return data;
		}

		if (cards[0].getamount() == cards[1].getamount() && cards[2].getamount() == cards[4].getamount()) {
			data.type = FULL_HOUSE;
			data.maxCard = cards[4]; 
			return data;
		}

		if (straight) {
			data.type = STRAIGHT;
			data.maxCard = cards[4];
			return data;
		}
	}

	return data;
}

bool checker::isFlush(vector<poker>& cards) {
	int suit = cards[0].gettype();
	for (int i = 1; i < 5; i++) {
		if (cards[i].gettype() != suit) return false;
	}
	return true;
}

bool checker::isStraight(vector<poker>& cards) {
	bool isNormal = true;
	for (int i = 0; i < 4; i++) {
		if (cards[i].getRankWeight() + 1 != cards[i + 1].getRankWeight()) {
			isNormal = false;
			break;
		}
	}
	if (isNormal) return true;

	if (cards[0].getamount() == 3 && cards[1].getamount() == 4 && cards[2].getamount() == 5 &&
		cards[3].getamount() == 1 && cards[4].getamount() == 2) {
		return true;
	}

	if (cards[0].getamount() == 3 && cards[1].getamount() == 4 && cards[2].getamount() == 5 &&
		cards[3].getamount() == 6 && cards[4].getamount() == 2) {
		return true;
	}

	return false;
}

bool checker::isValidPlay(PlayData newPlay, PlayData tablePlay) {
	if (newPlay.type == INVALID) return false;

	if (tablePlay.type == INVALID) return true;

	if (newPlay.count != tablePlay.count) return false;

	if (newPlay.count == 1 || newPlay.count == 2) {
		if (newPlay.type != tablePlay.type) return false;
		return newPlay.maxCard > tablePlay.maxCard;
	}

	if (newPlay.count == 5) {
		if (newPlay.type != tablePlay.type) {
			if (newPlay.type == FOUR_KIND || newPlay.type == STR_FLUSH) {
				return newPlay.type > tablePlay.type;
			}
			return false;
		}

		return newPlay.maxCard > tablePlay.maxCard;
	}

	return false;
}