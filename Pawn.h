#pragma once
#include "ChessBoard.h"

class Pawn : public Piece 
{
	public:
		Pawn();

		static bool pawnMove(Piece *piece, QGraphicsItem *collider, int chessboard[8][8]);
		static bool pawnCapture(Piece *piece, Piece *collider, int cb[8][8]);
		static bool canMovePawn(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);
		static bool canCapturePawn(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);

};

