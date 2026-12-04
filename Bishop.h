#pragma once
#include "ChessBoard.h"

class Bishop : public Piece
{
public:
	Bishop();

	static bool bishopMove(Piece *piece, QList<QGraphicsItem*> collider, int chessboard[8][8]);
	static bool bishopCapture(Piece *piece, Piece *collider, int chessboard[8][8]);
	static bool canMoveBishop(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);
	static bool canCaptureBishop(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);

};