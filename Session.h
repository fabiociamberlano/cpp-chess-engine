#pragma once
#include <QSettings>
#include <string>


class Session
{
public:
	Session(std::string org, std::string appname);
	~Session();

	void setList(QString newName);
	QList<QString> getList() { return list; }
	void setBoardState(int newState[8][8]);
	void setCounter(int newCounter);
	void setCurrentMove(int newMove);
	void setDifficulty(int d);
	void setName(QString temp);

	QList<QString> list;
	int boardState [8][8];
	int counter;
	int currentMove;
	int difficulty;
	QString name;

private:
	QSettings settings;
	void read();
	void write();
};