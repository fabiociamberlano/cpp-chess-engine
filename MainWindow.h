#pragma once
#include <QGraphicsView>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMediaPlayer>
#include <QLCDNumber>
#include "Session.h"
#include "ChessBoard.h"


class MainWindow : public QGraphicsView
{
	Q_OBJECT

public:
	MainWindow(QWidget* parent = nullptr);
	~MainWindow();

	QGraphicsScene scene;
	QHBoxLayout* hlay;
	QLineEdit* line;
	QList<QString> list;
	Piece* pieces[32] = {};
	QString name;

public slots:
	void mainMenu();
	void start1();
	void start2();
	void start3();
	void typeName();
	void start();
	void chooseElo();
	void load();
	void rank();
	void resetRank();
	void aiMove(int startRow, int startCol, int destRow, int destCol);
	void gameEnded(int winner);
private:
	Session session;
	QMediaPlayer* newgameSound;
};


class DigitalClock : public QLCDNumber
{
	Q_OBJECT

public:
	DigitalClock(QWidget* parent = nullptr);
	static DigitalClock* getInstance();
	int counter = 0;

private slots:
	void showTime();

private:
	static DigitalClock* instance;
};