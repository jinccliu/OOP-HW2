#include <iostream>
#include "manager.h"

using namespace std;

int main(){

	system("chcp 65001 > nul");

	int playersNum = 0;
	int rounds = 0;

	cout << "========================================" << endl;
	cout << "           大老二遊戲系統啟動           " << endl;
	cout << "========================================" << endl;

	while (playersNum < 2 || playersNum > 4) {
		cout << "請輸入玩家人數 (限定 2~4 人): ";
		cin >> playersNum;
		if (playersNum < 2 || playersNum > 4) {
			cout << "輸入錯誤！人數必須在 2 到 4 之間。\n";
		}
	}

	while (rounds <= 0) {
		cout << "請輸入要玩幾輪 (至少 1 輪): ";
		cin >> rounds;
		if (rounds <= 0) {
			cout << "輸入錯誤！輪數必須大於 0。\n";
		}
	}

	cout << "\n遊戲設定完成！(玩家: " << playersNum << " 人, 輪數: " << rounds << " 輪)" << endl;
	cout << "準備開始發牌...\n" << endl;

	manager game(playersNum, rounds);
	game.runGame();

	system("pause");

	return 0;
}


