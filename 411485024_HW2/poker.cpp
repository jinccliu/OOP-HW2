#include "poker.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

poker::poker() {
	type = 0;
	amount = 0;
	generateImage();
}

poker::poker(int t, int a) : type(t), amount(a){
	generateImage();
}

int poker::gettype() {
	return type;
}

int poker::getamount() {
	return amount;
}



void poker::settype(int t) {
	 type = t;
}

void poker::setamount(int a) {
	amount = a;
}


string poker::getLine(int lineNumber) {
	if (lineNumber >= 0 && lineNumber < image.size()) {
		return image[lineNumber];
	}
	else {
		return "";
	}
}

	void poker::generateImage() {
		string typesymbol;
		switch (type) {
		case 0:
			typesymbol = "S";
			break;
		case 1:
			typesymbol = "H";
			break;
		case 2:
			typesymbol = "D";
			break;
		case 3:
			typesymbol = "C";
			break;
		default:
			typesymbol = "?";
			break;
		}

		string amountstr;

		if (amount == 1) {
			amountstr = "A";
		}
		else if (amount == 11) {
			amountstr = "J";
		}
		else if (amount == 12) {
			amountstr = "Q";
		}
		else if (amount == 13) {
			amountstr = "K";
		}
		else {
			amountstr = to_string(amount);
		}

		string topamount = amountstr + (amount == 10 ? "" : " ");
		string bottomamount = (amount == 10 ? "" : " ") + amountstr;

		image.push_back("*******************");
		image.push_back("*"+ topamount + "               *");                      
		image.push_back("*"+ typesymbol+ "                *");  

		if (type == 0) {
			image.push_back("*        *        *");
			image.push_back("*       ***       *");
			image.push_back("*      *****      *");
			image.push_back("*     *******     *");
			image.push_back("*    *** * ***    *");
			image.push_back("*    **  *  **    *");
			image.push_back("*     *  *  *     *");
			image.push_back("*       ***       *");
			image.push_back("*      *****      *");
		}
		else if(type == 1){
			image.push_back("*     *     *     *");
			image.push_back("*    ***   ***    *");
			image.push_back("*   ***** *****   *");
			image.push_back("*  *************  *");
			image.push_back("*    *********    *");
			image.push_back("*     *******     *");
			image.push_back("*      *****      *");
			image.push_back("*       ***       *");
			image.push_back("*        *        *");
		}
		else if (type == 2) {
			image.push_back("*        *        *");
			image.push_back("*       ***       *");
			image.push_back("*      *****      *");
			image.push_back("*     *******     *");
			image.push_back("*    *********    *");
			image.push_back("*     *******     *");
			image.push_back("*      *****      *");
			image.push_back("*       ***       *");
			image.push_back("*        *        *");
		}
		else if (type == 3) {
			image.push_back("*        *        *");
			image.push_back("*      * * *      *");
			image.push_back("*    *   *   *    *");
			image.push_back("*  * * ***** * *  *");
			image.push_back("*    *   *   *    *");
			image.push_back("*        *        *");
			image.push_back("*        *        *");
			image.push_back("*       ***       *");
			image.push_back("*      *****      *");
		}
		
		image.push_back("*                " + typesymbol + "*");
		image.push_back("*               " + bottomamount + "*");
		image.push_back("*******************");
	}

	int poker::getRankWeight() const {
		if (amount == 2) return 15;
		if (amount == 1) return 14;
		return amount;
	}

	int poker::getSuitWeight() const {
		return 4 - type;
	}

	//-------運算子多載--------

	bool poker::operator>(const poker& other) const {
		if (this->getRankWeight() != other.getRankWeight()) {
			return this->getRankWeight() > other.getRankWeight();
		}
		return this->getSuitWeight() > other.getSuitWeight();
	}

	bool poker::operator<(const poker& other) const {
		if (this->getRankWeight() != other.getRankWeight()) {
			return this->getRankWeight() < other.getRankWeight();
		}
		return this->getSuitWeight() < other.getSuitWeight();
	}