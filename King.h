#pragma once
#include "ChessBoard.h"

class King : public Piece
{
public:
	King();

	static bool kingMove(Piece* piece, QList<QGraphicsItem*> collider);
	static bool kingCapture(Piece* piece, Piece* collider);
	static bool canMoveKing(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);
	static bool canCaptureKing(int startRow, int startCol, int destRow, int destCol, int cb[8][8]);

};