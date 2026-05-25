#include "manager.h"
#include <iostream>
#include <algorithm>
#include <random>
#include <sstream>

using namespace std;

manager::manager(int playerNum, int rounds) : playerCount(playerNum), totalRounds(rounds), currentRound(0){
	for (int i = 1; i <= playerCount; i++) {
		players.push_back(player(i));
	}
}

void manager::initFullDeck() {
	fullDeck.clear();
	for (int t = 0; t < 4; t++) {//花色
		for (int a = 1; a <= 13; a++) {//點數
			fullDeck.push_back(poker(t, a));
		}
	}
}

void manager::shuffleDeck() {
	random_device rd;
	mt19937 g(rd());
	shuffle(fullDeck.begin(), fullDeck.end(), g);
}

void manager::dealCards() {
	for (int i = 0; i < playerCount; i++) players[i].clearHand();

	int cardsPerperson = 52 / playerCount;
	int currentCardIdx = 0;

	for (int i = 0; i < playerCount; i++) {
		for (int j = 0; j < cardsPerperson; j++) {
			players[i].addCard(fullDeck[currentCardIdx++]);
		}
	}

	if (playerCount == 3 && currentCardIdx < 52) {//三人
		poker extraCard = fullDeck[currentCardIdx];

		for (int i = 0; i < playerCount; i++) {
			if (players[i].hasClub3()) {
				players[i].addCard(extraCard);
				break;
			}
		}
	}

	for (int i = 0; i < playerCount; i++) {
		players[i].sortHand();
	}
}

void manager::startNewRound() {
	currentRound++;
	cout << "--- 第" << currentRound << "輪開始 ---" << endl;

	initFullDeck();
	shuffleDeck();
	dealCards();

	for (int i = 0; i < playerCount; i++) {
		if (players[i].hasClub3()) {
			starterIdx = i;
			cout << "本輪由玩家 " << players[i].getId() << " (持有梅花3)先出牌" << endl;
			break;
		}
	}
}

void manager::runGame() {
	for (int r = 1; r <= totalRounds; r++) {
		startNewRound();

		currentPlayerIdx = starterIdx;
		passCount = 0;
		lastPlayIdx = starterIdx;
		hasPassed.assign(playerCount, false);

		isFirstTurn = true;
		tableCards.clear();
		tablePlay.type = INVALID;
		tablePlay.count = 0;

		bool roundOver = false;
		while (!roundOver) {
			roundOver = playTurn();

			if (!roundOver) {
				currentPlayerIdx = (currentPlayerIdx + 1) % playerCount;
			}
		}

		cout << "--- 本輪結束 ---" << endl;
		updateAndShowScores();
	}

	showFinalRanking();
}

void manager::updateAndShowScores() {
	struct FinishStatus {
		int index;
		int handsize;
	};
	vector<FinishStatus> results;
	for (int i = 0; i < playerCount; i++) {
		results.push_back({ i, players[i].getHandSize() });
	}

	sort(results.begin(), results.end(), [](const FinishStatus& a, const FinishStatus& b) {//問題
		return a.handsize < b.handsize;
	});

	lastRoundRanks.assign(playerCount, 0);
	cout << "\n========== 本輪計分表 ==========" << endl;
	for (int i = 0; i < playerCount; i++) {
		int pIdx = results[i].index;
		int points = 4 - i;
		players[pIdx].addScore(points);
		lastRoundRanks[pIdx] = i + 1; // 記錄名次 (1為第一名)
		cout << "玩家 " << players[pIdx].getId() << "：剩 " << results[i].handsize
			<< " 張牌，獲得 " << points << " 分 (目前總分: " << players[pIdx].getScore() << ")" << endl;
	}
	cout << "================================\n" << endl;
}

void manager::showFinalRanking() {
	cout << "\n\n****************************************" << endl;
	cout << "          遊戲結束！最終排名            " << endl;
	cout << "****************************************" << endl;

	vector<int> rankOrder;
	for (int i = 0; i < playerCount; i++) rankOrder.push_back(i);

	sort(rankOrder.begin(), rankOrder.end(), [&](int a, int b) {
		if (players[a].getScore() != players[b].getScore()) {
			return players[a].getScore() > players[b].getScore();
		}
		return lastRoundRanks[a] < lastRoundRanks[b];
		});

	for (int i = 0; i < playerCount; i++) {
		int pIdx = rankOrder[i];
		cout << "第 " << i + 1 << " 名：玩家 " << players[pIdx].getId()
			<< " (總積分: " << players[pIdx].getScore() << ")" << endl;
	}
	cout << "****************************************\n" << endl;
}

bool manager::playTurn() {
	player& p = players[currentPlayerIdx];

	if (passCount == playerCount - 1) {
		cout << "其他人都 Pass 了，桌面清空！" << endl;
		tableCards.clear();
		tablePlay.type = INVALID;
		tablePlay.count = 0;
		passCount = 0;
		lastPlayIdx = currentPlayerIdx;

		hasPassed.assign(playerCount, false);
	}

	cout << "\n========================================" << endl;
	cout << "現在輪到 玩家 " << p.getId() << " 出牌" << endl;

	if (hasPassed[currentPlayerIdx]) {
		cout << "玩家 " << p.getId() << " 先前已經 Pass 過了，本回合自動跳過！" << endl;
		passCount++;
		return false;
	}

	if (tablePlay.type == INVALID) {
		cout << "【目前桌面：空 (可自由出牌)】\n" << endl;
	}
	else {
		cout << "【目前桌面：" << tableCards.size() << "張牌】\n";
		for (int line = 0; line < 15; line++) {
			for (int i = 0; i < tableCards.size(); i++) {
				cout << tableCards[i].getLine(line) << " ";
			}
			cout << endl;
		}
		cout << endl; 
	}

	vector<int> selectedIndices;
	bool validMove = false;

	while (!validMove) {
		selectedIndices.clear();

		if (p.getId() == 1) {
			p.showHand();
			cout << "請輸入編號(空白隔開) 或輸入 pass: ";
			string input;
			getline(cin >> ws, input);

			if (input == "pass") {
				if (isFirstTurn || tablePlay.type == INVALID) {
					cout << "此時不可 pass！" << endl;
					continue;
				}
				passCount++;
				hasPassed[currentPlayerIdx] = true;
				cout << "玩家 1 選擇 Pass" << endl;
				return false;
			}

			stringstream ss(input);
			int idx;
			while (ss >> idx) selectedIndices.push_back(idx);
		}
		else {
			if (tablePlay.type == INVALID) {
				if (isFirstTurn) {
					for (int i = 0; i < p.getHandSize(); i++) {
						if (p.getCard(i).gettype() == 3 && p.getCard(i).getamount() == 3) {
							selectedIndices.push_back(i);
							break;
						}
					}
				}
				else {
					selectedIndices.push_back(0);
				}
			}
			else {
				bool found = false;
				int n = p.getHandSize();

				if (tablePlay.count == 1) {
					for (int i = 0; i < n && !found; i++) {
						vector<poker> tryCards = { p.getCard(i) };//問題
						if (checker::isValidPlay(checker::analyzePlay(tryCards), tablePlay)) {
							selectedIndices = { i };
							found = true;
						}
					}
				}else if(tablePlay.count == 2){
					for (int i = 0; i < n - 1 && !found; i++) {
						for (int j = i + 1; j < n && !found; j++) {
							vector<poker> tryCards = { p.getCard(i), p.getCard(j) };
							PlayData tryData = checker::analyzePlay(tryCards);
							if (tryData.type != INVALID && checker::isValidPlay(tryData, tablePlay)) {
								selectedIndices = { i, j };
								found = true;
							}
						}
					}
				}
				else if (tablePlay.count == 5) {
					for (int a = 0; a < n - 4 && !found; a++) {
						for (int b = a + 1; b < n - 3 && !found; b++) {
							for (int c = b + 1; c < n - 2 && !found; c++) {
								for (int d = c + 1; d < n - 1 && !found; d++) {
									for (int e = d + 1; e < n && !found; e++) {
										vector<poker> tryCards = { p.getCard(a), p.getCard(b), p.getCard(c), p.getCard(d), p.getCard(e) };
										PlayData tryData = checker::analyzePlay(tryCards);
										if (tryData.type != INVALID && checker::isValidPlay(tryData, tablePlay)) {
											selectedIndices = { a,b,c,d,e };
											found = true;
										}
									}
								}
							}
						}
					}
				}

				if (selectedIndices.empty()) {
					cout << "玩家 " << p.getId() << " 找不到合適的牌，選擇 Pass" << endl;
					passCount++;
					hasPassed[currentPlayerIdx] = true;
					return false;
				}
			}
		}

		vector<poker> selectedCards = p.getSelectCards(selectedIndices);
		PlayData currentPlay = checker::analyzePlay(selectedCards);

		if (isFirstTurn) {
			bool hasClub3 = false;
			for (auto& c : selectedCards) if (c.gettype() == 3 && c.getamount() == 3) hasClub3 = true;
			if (!hasClub3) {
				cout << "第一手必須包含梅花 3！" << endl;
				continue;
			}
		}

		if (checker::isValidPlay(currentPlay, tablePlay)) {
			tableCards = selectedCards;
			tablePlay = currentPlay;
			p.removeCards(selectedIndices);
			passCount = 0;
			isFirstTurn = false;
			validMove = true;
			cout << "玩家 " << p.getId() << " 出牌：";
			for (auto& c : selectedCards) {
				string suitStr = (c.gettype() == 0) ? "黑桃" : (c.gettype() == 1) ? "紅心" : (c.gettype() == 2) ? "方塊" : "梅花";
				string amountStr = (c.getamount() == 1) ? "A" : (c.getamount() == 11) ? "J" : (c.getamount() == 12) ? "Q" : (c.getamount() == 13) ? "K" : to_string(c.getamount());
				cout << "[" << suitStr << " " << amountStr << "] ";
			}
			cout << endl;
		}
		else {
			if (p.getId() == 1) {
				cout << "出牌不合法或不夠大，請重選！" << endl;
			}
			else {
				passCount++;
				hasPassed[currentPlayerIdx] = true;
				return false;
			}
		}

	} 
	return (p.getHandSize() == 0);
}