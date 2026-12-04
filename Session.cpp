#include "Session.h"

Session::Session(std::string org, std::string appname)
	: settings(org.c_str(), appname.c_str())
{
	read();

}

Session::~Session()
{
	write();
}

void Session::read()
{
	int size = settings.beginReadArray("rankList");

	for (int i = 0; i < size; i++)
	{
		settings.setArrayIndex(i);
		list.push_back(settings.value("rankList").toString());
	}

	settings.endArray();

	int size2 = settings.beginReadArray("boardState");

	int temp[64] = {};
	
	for (int i = 0; i < size2; i++)
	{
		settings.setArrayIndex(i);
	    temp[i] = settings.value("boardState").toInt();
		
	}

	settings.endArray();

	int k = 0;
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			boardState[i][j] = temp[k];
			k++;
		}
	}

	if(settings.contains("Counter"))
		counter = settings.value("Counter").toInt();

	if (settings.contains("CurrentMove"))
		currentMove = settings.value("CurrentMove").toInt();

	if (settings.contains("Difficulty"))
		difficulty = settings.value("Difficulty").toInt();

	if (settings.contains("Name"))
		name = settings.value("Name").toString();

}

void Session::write()
{
	settings.beginWriteArray("rankList");

	for (int i = 0; i < list.size(); i++)
	{
		settings.setArrayIndex(i);
		settings.setValue("rankList", list[i]);
	}

	settings.endArray();

	settings.beginWriteArray("boardState");

	int k = 0;
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			settings.setArrayIndex(k);
			settings.setValue("boardState", boardState[i][j]);
			k++;
		}
	}

	settings.endArray();

	settings.setValue("Counter", counter);

	settings.setValue("CurrentMove", currentMove);

	settings.setValue("Difficulty", difficulty);

	settings.setValue("Name", name);

}

void Session::setList(QString newName)
{
	list.append(newName);
}

void Session::setBoardState(int newState[8][8])
{
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			boardState[i][j] = newState[i][j];
		}
	}

}

void Session::setCounter(int newCounter)
{
	counter = newCounter;
}

void Session::setCurrentMove(int newMove)
{
	currentMove = newMove;
}

void Session::setDifficulty(int d)
{
	difficulty = d;
}

void Session::setName(QString temp)
{
	name = temp;
}
