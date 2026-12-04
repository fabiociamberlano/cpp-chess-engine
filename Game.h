#pragma once
#include "ChessBoard.h"
#include "MainWindow.h"
#include <QThread>


class Game : public QThread
{
	Q_OBJECT

public:
	Game();
	static Game* getInstance();

	void setTurn();
	QString getTurn(int moveNumber);
	void run();

	QString turn;
	int currentMove = 1;
	QList<int> validMovesWhite;
	QList<int> validMovesBlack;
	int difficulty = 0;
	bool isThinking = false;
	
	void possibleMovesWhite(int cb[8][8]);
	void possibleMovesBlack(int cb[8][8]);
	double evalBoard(int cb[8][8]);
	double getPieceValue(int piece, int i, int j);
	int utility(int cb[8][8]);

	int maxVal(int d, int cb[8][8], int alpha, int beta, int* best_move = 0);
	int minVal(int d, int cb[8][8], int alpha, int beta, int* best_move = 0);

private:
	static Game* instance;
signals:
	void aiMoved(int startRow, int startCol, int destRow, int destCol);
	void gameEnded(int winner);

};