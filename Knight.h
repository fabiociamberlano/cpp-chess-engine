#pragma once
#include "ChessBoard.h"

class Knight: public Piece
{
	public:
		Knight();

		static bool knightMove(Piece* piece, QList<QGraphicsItem*> collider, int cb[8][8]);
		static bool knightCapture(Piece* piece, Piece* collider, int cb[8][8]);
		static bool canMoveKnight(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);
		static bool canCaptureKnight(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);
};