#include "King.h"

King::King()
{

}

bool King::kingMove(Piece* piece, QList<QGraphicsItem*> collider) 
{
    int prevX = piece->getPrevPos().x();
    int prevY = piece->getPrevPos().y();
    QPointF nextSquare = collider[0]->pos();

    if ( nextSquare == QPointF(prevX, prevY - 80.0) || nextSquare == QPointF(prevX, prevY + 80.0) ||
        nextSquare == QPointF(prevX - 80.0, prevY) || nextSquare == QPointF(prevX + 80.0, prevY) ||
        nextSquare == QPointF(prevX - 80.0, prevY - 80.0) || nextSquare == QPointF(prevX + 80.0, prevY - 80.0) ||
        nextSquare == QPointF(prevX - 80.0, prevY + 80.0) || nextSquare == QPointF(prevX + 80.0, prevY + 80.0))
            return true;

    return false;
}

bool King::kingCapture(Piece* piece, Piece* collider)
{
    int prevX = piece->getPrevPos().x();
    int prevY = piece->getPrevPos().y();
    QPointF nextSquare = collider->pos();
    QString colliderColor;

    if (collider->getPieceName().at(0) == "B" && collider->getPieceName().at(1) == "_")
        colliderColor = "black";
    else
        colliderColor = "white";

    if (piece->getPieceName() == "W_King")
        if (colliderColor == "black")
        {
            if (collider->getPieceName() == "B_King")
                return false;
            
            if (nextSquare == QPointF(prevX, prevY - 80.0) || nextSquare == QPointF(prevX, prevY + 80.0) ||
                nextSquare == QPointF(prevX - 80.0, prevY) || nextSquare == QPointF(prevX + 80.0, prevY) ||
                nextSquare == QPointF(prevX - 80.0, prevY - 80.0) || nextSquare == QPointF(prevX + 80.0, prevY - 80.0) ||
                nextSquare == QPointF(prevX - 80.0, prevY + 80.0) || nextSquare == QPointF(prevX + 80.0, prevY + 80.0))
                    return true;

        }

    if (piece->getPieceName() == "B_King")
        if (colliderColor == "white")
        {
            if (collider->getPieceName() == "W_King")
                return false;

            if (nextSquare == QPointF(prevX, prevY - 80.0) || nextSquare == QPointF(prevX, prevY + 80.0) ||
                nextSquare == QPointF(prevX - 80.0, prevY) || nextSquare == QPointF(prevX + 80.0, prevY) ||
                nextSquare == QPointF(prevX - 80.0, prevY - 80.0) || nextSquare == QPointF(prevX + 80.0, prevY - 80.0) ||
                nextSquare == QPointF(prevX - 80.0, prevY + 80.0) || nextSquare == QPointF(prevX + 80.0, prevY + 80.0))
                    return true;

        }

    return false;
}

bool King::canMoveKing(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
	if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
		return false;

	if (cb[startRow][startCol] == 2)
	{
		if (destRow == (startRow - 1) && destCol == startCol)
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == startCol)
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == startRow && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == startRow && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 2;
					return false;
				}
			}
	}



	if (cb[startRow][startCol] == -2)
	{
		if (destRow == (startRow - 1) && destCol == startCol)
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == startCol)
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == startRow && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == startRow && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -2;
					return false;
				}
			}


	}

	return false;
}

bool King::canCaptureKing(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
	if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
		return false;

	int value = cb[destRow][destCol];

	if (cb[startRow][startCol] == 2)
	{
		if (destRow == (startRow - 1) && destCol == startCol)
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == startCol)
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == startRow && destCol == (startCol + 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == startRow && destCol == (startCol - 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 2;
					return false;
				}
			}

	}

	if (cb[startRow][startCol] == -2)
	{
		if (destRow == (startRow - 1) && destCol == startCol)
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == startCol)
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == startRow && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == startRow && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -2;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -2;
					return false;
				}
			}

	}

	return false;
}
