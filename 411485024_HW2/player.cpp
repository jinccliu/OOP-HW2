#include "player.h"
#include <iostream>
#include <algorithm>

using namespace std;

player::player(int playerID) : id(playerID), score(0) {

}

void player::addCard(poker p) {
	hand.push_back(p);
}

void player::clearHand() {
	hand.clear();
}

void player::sortHand() {
	sort(hand.begin(), hand.end());
}

bool player::hasClub3() {
	for (poker& p : hand) {//question
		if (p.gettype() == 3 && p.getamount() == 3) return true;
	}
	return false;
}

void player::showHand() {
	if (hand.empty()) return;

	int totalInHand = hand.size();
	int cardsPerRow = 13; 

	for (int rowStart = 0; rowStart < totalInHand; rowStart += cardsPerRow) {

		int rowEnd = min(rowStart + cardsPerRow, totalInHand);

		for (int line = 0; line < 15; line++) {
			for (int i = rowStart; i < rowEnd; i++) {
				cout << hand[i].getLine(line) << " ";
			}
			cout << endl;
		}

		for (int i = rowStart; i < rowEnd; i++) {
			if (i < 10) {
				cout << "        [" << i << "]         ";
			}
			else {
				cout << "        [" << i << "]        ";
			}
		}

		cout << "\n\n";
	}
}

int player::getHandSize() { return hand.size(); }
int player::getScore() { return score; }
void player::addScore(int points) { score += points; }
poker player::getCard(int index) { return hand[index]; }
void player::removeCard(int index) { hand.erase(hand.begin() + index); }

int player::getId() {
	return id;
}

vector<poker> player::getSelectCards(vector<int> indices) {
	vector<poker> selected;
	for (int idx : indices) {
		if (idx >= 0 && idx < hand.size()) {
			selected.push_back(hand[idx]);
		}
	}
	return selected;
}

void player::removeCards(vector<int> indices) {
	sort(indices.begin(), indices.end(), greater<int>());

	for (int idx : indices) {
		if (idx >= 0 && idx < hand.size()) {
			hand.erase(hand.begin() + idx);
		}
	}
}
