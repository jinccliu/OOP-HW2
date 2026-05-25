#ifndef POKER_H
#define POKER_H

#include <string>
#include <vector>

class poker{
private:
	int type;
	int amount;
	std::vector<std::string> image;
	void generateImage();

public:
	poker();
	poker(int t, int a);

	int gettype();
	int getamount();

	void settype(int t);
	void setamount(int a);

	std::string getLine(int linemember);

	int getRankWeight() const;
	int getSuitWeight() const;

	bool operator>(const poker& other) const;//比大小
	bool operator<(const poker& other) const;
};

#endif