#include "Knight.h"


Knight::Knight()
{

}

bool Knight::knightMove(Piece* piece, QList<QGraphicsItem*> collider, int cb[8][8]) 
{
    if (ChessBoard::underCheck(cb) == false)
    {
        int prevX = piece->getPrevPos().x();
        int prevY = piece->getPrevPos().y();
        QPointF nextSquare = collider[0]->pos();

        if (nextSquare == QPointF(prevX - 80.0, prevY + 160.0) || nextSquare == QPointF(prevX - 80.0, prevY - 160.0) ||
            nextSquare == QPointF(prevX + 80.0, prevY + 160.0) || nextSquare == QPointF(prevX + 80.0, prevY - 160.0) ||
            nextSquare == QPointF(prevX + 160.0, prevY + 80.0) || nextSquare == QPointF(prevX + 160.0, prevY - 80.0) ||
            nextSquare == QPointF(prevX - 160.0, prevY - 80.0) || nextSquare == QPointF(prevX - 160.0, prevY + 80.0))
            return true;
    }

    else if (ChessBoard::underCheck(cb) == true)
    {
        int prevX = piece->getPrevPos().x();
        int prevY = piece->getPrevPos().y();
        int nextX = collider[0]->pos().x();
        int nextY = collider[0]->pos().y();
        QPointF nextSquare = collider[0]->pos();
        int prevRow, prevCol, nextRow, nextCol;
        prevRow = ChessBoard::switchRow(prevY);
        prevCol = ChessBoard::switchCol(prevX);
        nextRow = ChessBoard::switchRow(nextY);
        nextCol = ChessBoard::switchCol(nextX);

        if (nextSquare == QPointF(prevX - 80.0, prevY + 160.0) || nextSquare == QPointF(prevX - 80.0, prevY - 160.0) ||
            nextSquare == QPointF(prevX + 80.0, prevY + 160.0) || nextSquare == QPointF(prevX + 80.0, prevY - 160.0) ||
            nextSquare == QPointF(prevX + 160.0, prevY + 80.0) || nextSquare == QPointF(prevX + 160.0, prevY - 80.0) ||
            nextSquare == QPointF(prevX - 160.0, prevY - 80.0) || nextSquare == QPointF(prevX - 160.0, prevY + 80.0))
        { 
            if (piece->getPieceName() == "W_Knight")
            {
                cb[nextRow][nextCol] = 3;
                cb[prevRow][prevCol] = 0;

                if (ChessBoard::underCheckWhite(cb) == false)
                    return true;
            }
            else
            {
                cb[nextRow][nextCol] = -3;
                cb[prevRow][prevCol] = 0;

                if (ChessBoard::underCheckBlack(cb) == false)
                    return true;
            }
        }

        return false;
    }

    return false;
}

bool Knight::knightCapture(Piece* piece, Piece* collider, int cb[8][8])
{
    if (ChessBoard::underCheck(cb) == false)
    {
        int prevX = piece->getPrevPos().x();
        int prevY = piece->getPrevPos().y();
        QPointF nextSquare = collider->pos();
        QString colliderColor;

        if (collider->getPieceName().at(0) == "B" && collider->getPieceName().at(1) == "_")
            colliderColor = "black";
        else
            colliderColor = "white";

        if (piece->getPieceName() == "W_Knight")
            if (colliderColor == "black")
            {
                if (collider->getPieceName() == "B_King")
                    return false;

                if (nextSquare == QPointF(prevX - 80.0, prevY + 160.0) || nextSquare == QPointF(prevX - 80.0, prevY - 160.0) ||
                    nextSquare == QPointF(prevX + 80.0, prevY + 160.0) || nextSquare == QPointF(prevX + 80.0, prevY - 160.0) ||
                    nextSquare == QPointF(prevX + 160.0, prevY + 80.0) || nextSquare == QPointF(prevX + 160.0, prevY - 80.0) ||
                    nextSquare == QPointF(prevX - 160.0, prevY - 80.0) || nextSquare == QPointF(prevX - 160.0, prevY + 80.0))
                    return true;

            }

        if (piece->getPieceName() == "B_Knight")
            if (colliderColor == "white")
            {
                if (collider->getPieceName() == "W_King")
                    return false;

                if (nextSquare == QPointF(prevX - 80.0, prevY + 160.0) || nextSquare == QPointF(prevX - 80.0, prevY - 160.0) ||
                    nextSquare == QPointF(prevX + 80.0, prevY + 160.0) || nextSquare == QPointF(prevX + 80.0, prevY - 160.0) ||
                    nextSquare == QPointF(prevX + 160.0, prevY + 80.0) || nextSquare == QPointF(prevX + 160.0, prevY - 80.0) ||
                    nextSquare == QPointF(prevX - 160.0, prevY - 80.0) || nextSquare == QPointF(prevX - 160.0, prevY + 80.0))
                    return true;

            }
    }

    else if (ChessBoard::underCheck(cb) == true)
    {
        int prevX = piece->getPrevPos().x();
        int prevY = piece->getPrevPos().y();
        int nextX = collider->pos().x();
        int nextY = collider->pos().y();
        QPointF nextSquare = collider->pos();
        int prevRow, prevCol, nextRow, nextCol;
        prevRow = ChessBoard::switchRow(prevY);
        prevCol = ChessBoard::switchCol(prevX);
        nextRow = ChessBoard::switchRow(nextY);
        nextCol = ChessBoard::switchCol(nextX);
        QString colliderColor;

        if (collider->getPieceName().at(0) == "B" && collider->getPieceName().at(1) == "_")
            colliderColor = "black";
        else
            colliderColor = "white";

        if (piece->getPieceName() == "W_Knight")
            if (colliderColor == "black")
            {
                if (collider->getPieceName() == "B_King")
                    return false;

                if (nextSquare == QPointF(prevX - 80.0, prevY + 160.0) || nextSquare == QPointF(prevX - 80.0, prevY - 160.0) ||
                    nextSquare == QPointF(prevX + 80.0, prevY + 160.0) || nextSquare == QPointF(prevX + 80.0, prevY - 160.0) ||
                    nextSquare == QPointF(prevX + 160.0, prevY + 80.0) || nextSquare == QPointF(prevX + 160.0, prevY - 80.0) ||
                    nextSquare == QPointF(prevX - 160.0, prevY - 80.0) || nextSquare == QPointF(prevX - 160.0, prevY + 80.0))
                {
                    cb[nextRow][nextCol] = 3;
                    cb[prevRow][prevCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                        return true;
                }


            }

        if (piece->getPieceName() == "B_Knight")
            if (colliderColor == "white")
            {
                if (collider->getPieceName() == "W_King")
                    return false;

                if (nextSquare == QPointF(prevX - 80.0, prevY + 160.0) || nextSquare == QPointF(prevX - 80.0, prevY - 160.0) ||
                    nextSquare == QPointF(prevX + 80.0, prevY + 160.0) || nextSquare == QPointF(prevX + 80.0, prevY - 160.0) ||
                    nextSquare == QPointF(prevX + 160.0, prevY + 80.0) || nextSquare == QPointF(prevX + 160.0, prevY - 80.0) ||
                    nextSquare == QPointF(prevX - 160.0, prevY - 80.0) || nextSquare == QPointF(prevX - 160.0, prevY + 80.0))
                {
                    cb[nextRow][nextCol] = -3;
                    cb[prevRow][prevCol] = 0;

                    if (ChessBoard::underCheckBlack(cb) == false)
                        return true;
                }

            }
    }

    return false;
}

bool Knight::canMoveKnight(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
	if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
		return false;

	if (cb[startRow][startCol] == 3)
	{
		if (destRow == (startRow - 2) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol + 2))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol + 2))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow + 2) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow + 2) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol - 2))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol - 2))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow - 2) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

	}

	if (cb[startRow][startCol] == -3)
	{
		if (destRow == (startRow - 2) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol + 2))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol + 2))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow + 2) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow + 2) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol - 2))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol - 2))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow - 2) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 0)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = 0;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

	}

	return false;
}

bool Knight::canCaptureKnight(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
	if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
		return false;

	int value = cb[destRow][destCol];

	if (cb[startRow][startCol] == 3)
	{
		if (destRow == (startRow - 2) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol + 2))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol + 2))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow + 2) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow + 2) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol - 2))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol - 2))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

		if (destRow == (startRow - 2) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
			{
				cb[destRow][destCol] = 3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckWhite(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = 3;
					return false;
				}
			}

	}

	if (cb[startRow][startCol] == -3)
	{
		if (destRow == (startRow - 2) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol + 2))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol + 2))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow + 2) && destCol == (startCol + 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow + 2) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow + 1) && destCol == (startCol - 2))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow - 1) && destCol == (startCol - 2))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

		if (destRow == (startRow - 2) && destCol == (startCol - 1))
			if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
			{
				cb[destRow][destCol] = -3;
				cb[startRow][startCol] = 0;

				if (ChessBoard::underCheckBlack(cb) == false)
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return true;
				}
				else
				{
					cb[destRow][destCol] = value;
					cb[startRow][startCol] = -3;
					return false;
				}
			}

	}

	return false;
}
