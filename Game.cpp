#include "Game.h"
#include "PositionEvaluation.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include <algorithm>
#include <iostream>

extern int defaultBoardState[8][8];

Game::Game()
{
   

}

void Game::setTurn()
{
	turn = getTurn(currentMove);

	//comment this code below to play 1 vs 1
	if (turn == "black") 
		start();
			
}

QString Game::getTurn(int moveNumber)
{
	if (moveNumber % 2 == 1)
	{
		return "white";
	}
	else
	{
		return "black";
	}
}

Game* Game::instance = 0;
Game* Game::getInstance()
{
	if (instance == 0)
	{
		instance = new Game();
	}

	return instance;
}


void Game::run()
{
	Game* game = Game::getInstance();
	game->isThinking = true;
	
	int startRow = 0; int startCol = 0; int destRow = 0; int destCol = 0;

	validMovesBlack.clear();
	validMovesWhite.clear();
	possibleMovesBlack(defaultBoardState);
	int movesNumberBlack = (validMovesBlack.length() / 4);
	
	if (movesNumberBlack == 0 && ChessBoard::underCheckBlack(defaultBoardState) == false)
	{
		emit gameEnded(0);	
		return;
	}

	if (movesNumberBlack == 0 && ChessBoard::underCheckBlack(defaultBoardState) == true)
	{
		emit gameEnded(1);
		return;
	}

	int bestMove = 0;
	
	validMovesBlack.clear();
	maxVal(difficulty, defaultBoardState, -99999, 99999, &bestMove);

	validMovesBlack.clear();
	possibleMovesBlack(defaultBoardState);

	startRow = validMovesBlack[(bestMove * 4) -4];
	startCol = validMovesBlack[(bestMove * 4) -3];
	destRow = validMovesBlack[(bestMove * 4) - 2];
	destCol = validMovesBlack[(bestMove * 4) - 1];


	defaultBoardState[destRow][destCol] = defaultBoardState[startRow][startCol];
	defaultBoardState[startRow][startCol] = 0;
	emit aiMoved(startRow, startCol, destRow, destCol);

	validMovesWhite.clear();
	possibleMovesWhite(defaultBoardState);
	int movesNumberWhite = (validMovesWhite.length() / 4);

	game->isThinking = false;
	game->currentMove++;

	if (movesNumberWhite == 0 && ChessBoard::underCheckWhite(defaultBoardState) == false)
	{
		emit gameEnded(0);
		return;
	}

	if (movesNumberWhite == 0 && ChessBoard::underCheckWhite(defaultBoardState) == true)
	{
		emit gameEnded(2);
		return;
	}

	
	
}


int Game::maxVal(int d, int cb[8][8], int alpha, int beta, int* best_move)
{
	validMovesBlack.clear();

	if (d == 0)
		return -evalBoard(cb);

	bool promotion = false;
	int vMax = -99999;
	int startRow = 0; int startCol = 0; int destRow = 0; int destCol = 0;

	possibleMovesBlack(cb);
	QList<int> validMovesBlackCopy = validMovesBlack;
	int moveNumber = (validMovesBlackCopy.length() / 4);

	if (moveNumber == 0)
		return (d+1)*utility(cb);

	for (int i = 1; i <= moveNumber; i++)
	{
		startRow = validMovesBlackCopy[(i * 4) - 4];
		startCol = validMovesBlackCopy[(i * 4) - 3];
		destRow = validMovesBlackCopy[(i * 4) - 2];
		destCol = validMovesBlackCopy[(i * 4) - 1];
		int value = cb[destRow][destCol];

		cb[destRow][destCol] = cb[startRow][startCol];

		if (destRow == 7 && cb[startRow][startCol] == -1)
		{
			cb[destRow][destCol] = -9;
			promotion = true;
		}

		cb[startRow][startCol] = 0;

		
		int mVal = minVal(d - 1, cb, alpha, beta);

		if (mVal > vMax)
		{
			vMax = mVal;
			if (best_move)
				*best_move = i;
		}

		if (mVal > alpha)
			alpha = mVal;
		
		if (promotion == true)
		{
			cb[startRow][startCol] = -1;
			cb[destRow][destCol] = value;
			promotion = false;
		}
		else
		{
			cb[startRow][startCol] = cb[destRow][destCol];
			cb[destRow][destCol] = value;
		}

		if (mVal >= beta)
			break;

	}
	
	return vMax;

}

int Game::minVal(int d, int cb[8][8], int alpha, int beta, int* best_move)
{
	validMovesWhite.clear();

	if (d == 0)
		return -evalBoard(cb);

	bool promotion = false;
	int vMin = 99999;
	int startRow = 0; int startCol = 0; int destRow = 0; int destCol = 0;

	possibleMovesWhite(cb);
	QList<int> validMovesWhiteCopy = validMovesWhite;
	int moveNumber = (validMovesWhiteCopy.length() / 4);

	if (moveNumber == 0)
		return (d+1)*utility(cb);

	for (int i = 1; i <= moveNumber; i++)
	{
		startRow = validMovesWhiteCopy[(i * 4) - 4];
		startCol = validMovesWhiteCopy[(i * 4) - 3];
		destRow = validMovesWhiteCopy[(i * 4) - 2];
		destCol = validMovesWhiteCopy[(i * 4) - 1];
		int value = cb[destRow][destCol];

		cb[destRow][destCol] = cb[startRow][startCol];

		if (destRow == 0 && cb[startRow][startCol] == 1)
		{
			cb[destRow][destCol] = 9;
			promotion = true;
		}

		cb[startRow][startCol] = 0;

		int mVal = maxVal(d - 1, cb, alpha, beta);

		if (mVal < vMin)
		{
			vMin = mVal;
			if (best_move)
				*best_move = i;
		}

		if (mVal < beta)
			beta = mVal;

		if (promotion == true)
		{
			cb[startRow][startCol] = 1;
			cb[destRow][destCol] = value;
			promotion = false;
		}
		else
		{
			cb[startRow][startCol] = cb[destRow][destCol];
			cb[destRow][destCol] = value;
		}

		if (mVal <= alpha)
			break;

	}

	return vMin;
}

int Game::utility(int cb[8][8])
{
	if ((validMovesWhite.length() / 4) == 0 && ChessBoard::underCheckWhite(cb) == true)
		return 1000;
	else if ((validMovesBlack.length() / 4) == 0 && ChessBoard::underCheckBlack(cb) == true)
		return -1000;
	else
		return 0;

}



void Game::possibleMovesWhite(int cb[8][8])
{
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			if (cb[i][j] == 1)
			{
				if (Pawn::canMovePawn(i, j, i - 1, j, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j);

				}

				if (Pawn::canMovePawn(i, j, i - 2, j, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 2);
					validMovesWhite.push_back(j);
				}

				if (Pawn::canCapturePawn(i, j, i - 1, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j + 1);
				}

				if (Pawn::canCapturePawn(i, j, i - 1, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j - 1);
				}
			}

			if (cb[i][j] == 5)
			{
				for (int k = 1; k < 8; k++)
				{
					if (Rook::canMoveRook(i, j, i + k, j, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j);
					}

					if (Rook::canMoveRook(i, j, i - k, j, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j);
					}

					if (Rook::canMoveRook(i, j, i, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j + k);
					}

					if (Rook::canMoveRook(i, j, i, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j - k);
					}

					if (Rook::canCaptureRook(i, j, i + k, j, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j);
					}

					if (Rook::canCaptureRook(i, j, i - k, j, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j);
					}

					if (Rook::canCaptureRook(i, j, i, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j + k);
					}

					if (Rook::canCaptureRook(i, j, i, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j - k);
					}

				}
			}

			if (cb[i][j] == 4)
			{
				for (int k = 1; k < 8; k++)
				{
					if (Bishop::canMoveBishop(i, j, i - k, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j + k);
					}

					if (Bishop::canMoveBishop(i, j, i - k, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j - k);
					}

					if (Bishop::canMoveBishop(i, j, i + k, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j + k);

					}

					if (Bishop::canMoveBishop(i, j, i + k, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j - k);

					}

					if (Bishop::canCaptureBishop(i, j, i - k, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j + k);
					}

					if (Bishop::canCaptureBishop(i, j, i - k, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j - k);
					}

					if (Bishop::canCaptureBishop(i, j, i + k, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j + k);

					}

					if (Bishop::canCaptureBishop(i, j, i + k, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j - k);

					}


				}
			}

			if (cb[i][j] == 3)
			{
				if (Knight::canMoveKnight(i, j, i - 2, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 2);
					validMovesWhite.push_back(j + 1);
				}

				if (Knight::canMoveKnight(i, j, i - 1, j + 2, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j + 2);
				}

				if (Knight::canMoveKnight(i, j, i + 1, j + 2, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j + 2);
				}

				if (Knight::canMoveKnight(i, j, i + 2, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 2);
					validMovesWhite.push_back(j + 1);
				}

				if (Knight::canMoveKnight(i, j, i + 2, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 2);
					validMovesWhite.push_back(j - 1);
				}

				if (Knight::canMoveKnight(i, j, i + 1, j - 2, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j - 2);
				}

				if (Knight::canMoveKnight(i, j, i - 1, j - 2, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j - 2);

				}

				if (Knight::canMoveKnight(i, j, i - 2, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 2);
					validMovesWhite.push_back(j - 1);
				}

				if (Knight::canCaptureKnight(i, j, i - 2, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 2);
					validMovesWhite.push_back(j + 1);
				}

				if (Knight::canCaptureKnight(i, j, i - 1, j + 2, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j + 2);
				}

				if (Knight::canCaptureKnight(i, j, i + 1, j + 2, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j + 2);
				}

				if (Knight::canCaptureKnight(i, j, i + 2, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 2);
					validMovesWhite.push_back(j + 1);
				}

				if (Knight::canCaptureKnight(i, j, i + 2, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 2);
					validMovesWhite.push_back(j - 1);
				}

				if (Knight::canCaptureKnight(i, j, i + 1, j - 2, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j - 2);
				}

				if (Knight::canCaptureKnight(i, j, i - 1, j - 2, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j - 2);

				}

				if (Knight::canCaptureKnight(i, j, i - 2, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 2);
					validMovesWhite.push_back(j - 1);
				}
			}

			if (cb[i][j] == 9)
			{
				for (int k = 1; k < 8; k++)
				{
					if (Queen::canMoveQueen(i, j, i + k, j, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j);
					}

					if (Queen::canMoveQueen(i, j, i - k, j, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j);
					}

					if (Queen::canMoveQueen(i, j, i, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j + k);
					}

					if (Queen::canMoveQueen(i, j, i, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j - k);
					}

					if (Queen::canMoveQueen(i, j, i - k, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j + k);
					}

					if (Queen::canMoveQueen(i, j, i - k, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j - k);
					}

					if (Queen::canMoveQueen(i, j, i + k, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j + k);
					}

					if (Queen::canMoveQueen(i, j, i + k, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j - k);
					}

					if (Queen::canCaptureQueen(i, j, i + k, j, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j);
					}

					if (Queen::canCaptureQueen(i, j, i - k, j, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j);
					}

					if (Queen::canCaptureQueen(i, j, i, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j + k);
					}

					if (Queen::canCaptureQueen(i, j, i, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j - k);
					}

					if (Queen::canCaptureQueen(i, j, i - k, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j + k);
					}

					if (Queen::canCaptureQueen(i, j, i - k, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i - k);
						validMovesWhite.push_back(j - k);
					}

					if (Queen::canCaptureQueen(i, j, i + k, j + k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j + k);
					}

					if (Queen::canCaptureQueen(i, j, i + k, j - k, cb) == true)
					{
						validMovesWhite.push_back(i);
						validMovesWhite.push_back(j);
						validMovesWhite.push_back(i + k);
						validMovesWhite.push_back(j - k);
					}

				}
			}

			if (cb[i][j] == 2)
			{
				if (King::canMoveKing(i, j, i + 1, j, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j);
				}

				if (King::canMoveKing(i, j, i - 1, j, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j);
				}

				if (King::canMoveKing(i, j, i, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j + 1);
				}

				if (King::canMoveKing(i, j, i, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j - 1);
				}

				if (King::canMoveKing(i, j, i + 1, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j - 1);
				}

				if (King::canMoveKing(i, j, i + 1, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j + 1);
				}

				if (King::canMoveKing(i, j, i - 1, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j + 1);
				}

				if (King::canMoveKing(i, j, i - 1, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j - 1);
				}

				if (King::canCaptureKing(i, j, i + 1, j, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j);
				}

				if (King::canCaptureKing(i, j, i - 1, j, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j);
				}

				if (King::canCaptureKing(i, j, i, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j + 1);
				}

				if (King::canCaptureKing(i, j, i, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j - 1);
				}

				if (King::canCaptureKing(i, j, i + 1, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j - 1);
				}

				if (King::canCaptureKing(i, j, i + 1, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i + 1);
					validMovesWhite.push_back(j + 1);
				}

				if (King::canCaptureKing(i, j, i - 1, j + 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j + 1);
				}

				if (King::canCaptureKing(i, j, i - 1, j - 1, cb) == true)
				{
					validMovesWhite.push_back(i);
					validMovesWhite.push_back(j);
					validMovesWhite.push_back(i - 1);
					validMovesWhite.push_back(j - 1);
				}

			}
		}
	}
}

void Game::possibleMovesBlack(int cb[8][8])
{
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			if (cb[i][j] == -1)
			{
				if (Pawn::canMovePawn(i, j, i + 1, j, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j);

				}

				if (Pawn::canMovePawn(i, j, i + 2, j, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 2);
					validMovesBlack.push_back(j);
				}

				if (Pawn::canCapturePawn(i, j, i + 1, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j + 1);
				}

				if (Pawn::canCapturePawn(i, j, i + 1, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j - 1);
				}
			}

			if (cb[i][j] == -5)
			{
				for (int k = 1; k < 8; k++)
				{
					if (Rook::canMoveRook(i, j, i + k, j, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j);
					}

					if (Rook::canMoveRook(i, j, i - k, j, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j);
					}

					if (Rook::canMoveRook(i, j, i, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j + k);
					}

					if (Rook::canMoveRook(i, j, i, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j - k);
					}

					if (Rook::canCaptureRook(i, j, i + k, j, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j);
					}

					if (Rook::canCaptureRook(i, j, i - k, j, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j);
					}

					if (Rook::canCaptureRook(i, j, i, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j + k);
					}

					if (Rook::canCaptureRook(i, j, i, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j - k);
					}

				}
			}

			if (cb[i][j] == -4)
			{
				for (int k = 1; k < 8; k++)
				{
					if (Bishop::canMoveBishop(i, j, i - k, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j + k);
					}

					if (Bishop::canMoveBishop(i, j, i - k, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j - k);
					}

					if (Bishop::canMoveBishop(i, j, i + k, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j + k);

					}

					if (Bishop::canMoveBishop(i, j, i + k, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j - k);

					}

					if (Bishop::canCaptureBishop(i, j, i - k, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j + k);
					}

					if (Bishop::canCaptureBishop(i, j, i - k, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j - k);
					}

					if (Bishop::canCaptureBishop(i, j, i + k, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j + k);

					}

					if (Bishop::canCaptureBishop(i, j, i + k, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j - k);

					}


				}
			}

			if (cb[i][j] == -3)
			{
				if (Knight::canMoveKnight(i, j, i - 2, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 2);
					validMovesBlack.push_back(j + 1);
				}

				if (Knight::canMoveKnight(i, j, i - 1, j + 2, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j + 2);
				}

				if (Knight::canMoveKnight(i, j, i + 1, j + 2, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j + 2);
				}

				if (Knight::canMoveKnight(i, j, i + 2, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 2);
					validMovesBlack.push_back(j + 1);
				}

				if (Knight::canMoveKnight(i, j, i + 2, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 2);
					validMovesBlack.push_back(j - 1);
				}

				if (Knight::canMoveKnight(i, j, i + 1, j - 2, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j - 2);
				}

				if (Knight::canMoveKnight(i, j, i - 1, j - 2, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j - 2);

				}

				if (Knight::canMoveKnight(i, j, i - 2, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 2);
					validMovesBlack.push_back(j - 1);
				}

				if (Knight::canCaptureKnight(i, j, i - 2, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 2);
					validMovesBlack.push_back(j + 1);
				}

				if (Knight::canCaptureKnight(i, j, i - 1, j + 2, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j + 2);
				}

				if (Knight::canCaptureKnight(i, j, i + 1, j + 2, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j + 2);
				}

				if (Knight::canCaptureKnight(i, j, i + 2, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 2);
					validMovesBlack.push_back(j + 1);
				}

				if (Knight::canCaptureKnight(i, j, i + 2, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 2);
					validMovesBlack.push_back(j - 1);
				}

				if (Knight::canCaptureKnight(i, j, i + 1, j - 2, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j - 2);
				}

				if (Knight::canCaptureKnight(i, j, i - 1, j - 2, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j - 2);

				}

				if (Knight::canCaptureKnight(i, j, i - 2, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 2);
					validMovesBlack.push_back(j - 1);
				}
			}

			if (cb[i][j] == -9)
			{
				for (int k = 1; k < 8; k++)
				{
					if (Queen::canMoveQueen(i, j, i + k, j, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j);
					}

					if (Queen::canMoveQueen(i, j, i - k, j, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j);
					}

					if (Queen::canMoveQueen(i, j, i, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j + k);
					}

					if (Queen::canMoveQueen(i, j, i, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j - k);
					}

					if (Queen::canMoveQueen(i, j, i - k, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j + k);
					}

					if (Queen::canMoveQueen(i, j, i - k, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j - k);
					}

					if (Queen::canMoveQueen(i, j, i + k, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j + k);
					}

					if (Queen::canMoveQueen(i, j, i + k, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j - k);
					}

					if (Queen::canCaptureQueen(i, j, i + k, j, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j);
					}

					if (Queen::canCaptureQueen(i, j, i - k, j, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j);
					}

					if (Queen::canCaptureQueen(i, j, i, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j + k);
					}

					if (Queen::canCaptureQueen(i, j, i, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j - k);
					}

					if (Queen::canCaptureQueen(i, j, i - k, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j + k);
					}

					if (Queen::canCaptureQueen(i, j, i - k, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i - k);
						validMovesBlack.push_back(j - k);
					}

					if (Queen::canCaptureQueen(i, j, i + k, j + k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j + k);
					}

					if (Queen::canCaptureQueen(i, j, i + k, j - k, cb) == true)
					{
						validMovesBlack.push_back(i);
						validMovesBlack.push_back(j);
						validMovesBlack.push_back(i + k);
						validMovesBlack.push_back(j - k);
					}

				}
			}

			if (cb[i][j] == -2)
			{
				if (King::canMoveKing(i, j, i + 1, j, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j);
				}

				if (King::canMoveKing(i, j, i - 1, j, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j);
				}

				if (King::canMoveKing(i, j, i, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j + 1);
				}

				if (King::canMoveKing(i, j, i, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j - 1);
				}

				if (King::canMoveKing(i, j, i + 1, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j - 1);
				}

				if (King::canMoveKing(i, j, i + 1, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j + 1);
				}

				if (King::canMoveKing(i, j, i - 1, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j + 1);
				}

				if (King::canMoveKing(i, j, i - 1, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j - 1);
				}

				if (King::canCaptureKing(i, j, i + 1, j, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j);
				}

				if (King::canCaptureKing(i, j, i - 1, j, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j);
				}

				if (King::canCaptureKing(i, j, i, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j + 1);
				}

				if (King::canCaptureKing(i, j, i, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j - 1);
				}

				if (King::canCaptureKing(i, j, i + 1, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j - 1);
				}

				if (King::canCaptureKing(i, j, i + 1, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i + 1);
					validMovesBlack.push_back(j + 1);
				}

				if (King::canCaptureKing(i, j, i - 1, j + 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j + 1);
				}

				if (King::canCaptureKing(i, j, i - 1, j - 1, cb) == true)
				{
					validMovesBlack.push_back(i);
					validMovesBlack.push_back(j);
					validMovesBlack.push_back(i - 1);
					validMovesBlack.push_back(j - 1);
				}

			}
		}
	}
}

double Game::evalBoard(int cb[8][8])
{
	double totalEval = 0;

	for (int i = 0; i < 8; i++) 
	{
		for (int j = 0; j < 8; j++) 
		{
			totalEval = totalEval + getPieceValue(cb[i][j], i, j);
		}
	}

	return totalEval;
}

double Game::getPieceValue(int piece, int i, int j)
{
	
	if (piece == 1)
		return 10 + pawnEvalWhite[i][j];
	else if (piece == 3)
		return 30 + knightEval[i][j];
	else if (piece == 4)
		return 32.5 + bishopEvalWhite[i][j];
	else if (piece == 5)
		return 50 + rookEvalWhite[i][j];
	else if (piece == 9)
		return 90 + queenEval[i][j];
	else if (piece == 2)
		return 900 + kingEvalWhite[i][j];

	else if (piece == -1)
		return -(10 + pawnEvalBlack[i][j]);
	else if (piece == -3)
		return -(30 + knightEval[i][j]);
	else if (piece == -4)
		return -(32.5 + bishopEvalBlack[i][j]);
	else if (piece == -5)
		return -(50 + rookEvalBlack[i][j]);
	else if (piece == -9)
		return -(90 + queenEval[i][j]);
	else if (piece == -2)
		return -(900 + kingEvalBlack[i][j]);

	else
		return 0;

}


