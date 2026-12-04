#pragma once
#include "ChessBoard.h"

class Rook : public Piece
{
	public:
		Rook();

		static bool rookMove(Piece *piece, QList<QGraphicsItem*> collider, int chessboard[8][8]);
		static bool rookCapture(Piece *piece, Piece *collider, int chessboard[8][8]);
		static bool canMoveRook(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);
		static bool canCaptureRook(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);

};