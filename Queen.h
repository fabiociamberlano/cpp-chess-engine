#pragma once
#include "ChessBoard.h"

class Queen : public Piece
{
	public:
		Queen();

		static bool queenMove(Piece* piece, QList<QGraphicsItem*> collider, int chessboard[8][8]);
		static bool queenCapture(Piece* piece, Piece* collider, int chessboard[8][8]);
		static bool canMoveQueen(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);
		static bool canCaptureQueen(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);

};