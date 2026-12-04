#include "Bishop.h"

Bishop::Bishop()
{

}

bool Bishop::bishopMove(Piece *piece, QList<QGraphicsItem*> collider, int chessboard[8][8])
{
    if (ChessBoard::underCheck(chessboard) == false)
    {
        int prevX = piece->getPrevPos().x();
        int prevY = piece->getPrevPos().y();
        QPointF nextSquare = collider[0]->pos();

        int row;
        int col;

        row = ChessBoard::switchRow(prevY);
        col = ChessBoard::switchCol(prevX);

        for (int i = 1; i < 9; i++)
        {
            if (nextSquare == QPointF(prevX + (80.0 * i), prevY - (80.0 * i)))
                if (ChessBoard::occupiedUpRight(row, ChessBoard::switchRow(prevY - (80.0 * i)), col, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                    return true;

            if (nextSquare == QPointF(prevX + (80.0 * i), prevY + (80.0 * i)))
                if (ChessBoard::occupiedDownRight(row, ChessBoard::switchRow(prevY + (80.0 * i)), col, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                    return true;

            if (nextSquare == QPointF(prevX - (80.0 * i), prevY + (80.0 * i)))
                if (ChessBoard::occupiedDownLeft(row, ChessBoard::switchRow(prevY + (80.0 * i)), col, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                    return true;

            if (nextSquare == QPointF(prevX - (80.0 * i), prevY - (80.0 * i)))
                if (ChessBoard::occupiedUpLeft(row, ChessBoard::switchRow(prevY - (80.0 * i)), col, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                    return true;
        }
    }

    else if (ChessBoard::underCheck(chessboard) == true)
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

        for (int i = 1; i < 9; i++)
        {
            if (nextSquare == QPointF(prevX + (80.0 * i), prevY - (80.0 * i)))
                if (ChessBoard::occupiedUpRight(prevRow, ChessBoard::switchRow(prevY - (80.0 * i)), prevCol, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                {
                    if (piece->getPieceName() == "W_Bishop")
                    {
                        chessboard[nextRow][nextCol] = 4;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(chessboard) == false)
                            return true;
                    }
                    else
                    {
                        chessboard[nextRow][nextCol] = -4;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(chessboard) == false)
                            return true;
                    }
                }

            if (nextSquare == QPointF(prevX + (80.0 * i), prevY + (80.0 * i)))
                if (ChessBoard::occupiedDownRight(prevRow, ChessBoard::switchRow(prevY + (80.0 * i)), prevCol, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                {
                    if (piece->getPieceName() == "W_Bishop")
                    {
                        chessboard[nextRow][nextCol] = 4;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(chessboard) == false)
                            return true;

                    }
                    else
                    {
                        chessboard[nextRow][nextCol] = -4;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(chessboard) == false)
                            return true;
                    }
                }

            if (nextSquare == QPointF(prevX - (80.0 * i), prevY + (80.0 * i)))
                if (ChessBoard::occupiedDownLeft(prevRow, ChessBoard::switchRow(prevY + (80.0 * i)), prevCol, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                {
                    if (piece->getPieceName() == "W_Bishop")
                    {
                        chessboard[nextRow][nextCol] = 4;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(chessboard) == false)
                            return true;
                    }
                    else
                    {
                        chessboard[nextRow][nextCol] = -4;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(chessboard) == false)
                            return true;
                    }
                }

            if (nextSquare == QPointF(prevX - (80.0 * i), prevY - (80.0 * i)))
                if (ChessBoard::occupiedUpLeft(prevRow, ChessBoard::switchRow(prevY - (80.0 * i)), prevCol, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                {
                    if (piece->getPieceName() == "W_Bishop")
                    {
                        chessboard[nextRow][nextCol] = 4;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(chessboard) == false)
                            return true;
                    }
                    else
                    {
                        chessboard[nextRow][nextCol] = -4;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(chessboard) == false)
                            return true;
                    }
                }
        }
        return false;

        
    }

    return false;
}

bool Bishop::bishopCapture(Piece *piece, Piece *collider, int chessboard[8][8])
{
    if (ChessBoard::underCheck(chessboard) == false)
    {
        int prevX = piece->getPrevPos().x();
        int prevY = piece->getPrevPos().y();
        QPointF nextSquare = collider->pos();
        QString colliderColor;

        int row;
        int col;

        row = ChessBoard::switchRow(prevY);
        col = ChessBoard::switchCol(prevX);

        if (collider->getPieceName().at(0) == "B" && collider->getPieceName().at(1) == "_")
            colliderColor = "black";
        else
            colliderColor = "white";

        if (piece->getPieceName() == "W_Bishop")
            if (colliderColor == "black")
            {
                if (collider->getPieceName() == "B_King")
                    return false;

                for (int i = 1; i < 9; i++)
                {
                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUpRight(row, ChessBoard::switchRow(prevY - (80.0 * i)), col, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDownRight(row, ChessBoard::switchRow(prevY + (80.0 * i)), col, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDownLeft(row, ChessBoard::switchRow(prevY + (80.0 * i)), col, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUpLeft(row, ChessBoard::switchRow(prevY - (80.0 * i)), col, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                            return true;
                }
            }

        if (piece->getPieceName() == "B_Bishop")
            if (colliderColor == "white")
            {
                if (collider->getPieceName() == "W_King")
                    return false;

                for (int i = 1; i < 9; i++)
                {
                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUpRight(row, ChessBoard::switchRow(prevY - (80.0 * i)), col, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDownRight(row, ChessBoard::switchRow(prevY + (80.0 * i)), col, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDownLeft(row, ChessBoard::switchRow(prevY + (80.0 * i)), col, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUpLeft(row, ChessBoard::switchRow(prevY - (80.0 * i)), col, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                            return true;
                }
            }
    }

    else if (ChessBoard::underCheck(chessboard) == true)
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

        if (piece->getPieceName() == "W_Bishop")
            if (colliderColor == "black")
            {
                if (collider->getPieceName() == "B_King")
                    return false;

                for (int i = 1; i < 9; i++)
                {
                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUpRight(prevRow, ChessBoard::switchRow(prevY - (80.0 * i)), prevCol, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = 4;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(chessboard) == false)
                                return true;
                        }

                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDownRight(prevRow, ChessBoard::switchRow(prevY + (80.0 * i)), prevCol, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = 4;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(chessboard) == false)
                                return true;
                        }

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDownLeft(prevRow, ChessBoard::switchRow(prevY + (80.0 * i)), prevCol, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = 4;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(chessboard) == false)
                                return true;
                        }

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUpLeft(prevRow, ChessBoard::switchRow(prevY - (80.0 * i)), prevCol, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = 4;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(chessboard) == false)
                                return true;
                        }
                }
            }

        if (piece->getPieceName() == "B_Bishop")
            if (colliderColor == "white")
            {
                if (collider->getPieceName() == "W_King")
                    return false;

                for (int i = 1; i < 9; i++)
                {
                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUpRight(prevRow, ChessBoard::switchRow(prevY - (80.0 * i)), prevCol, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = -4;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(chessboard) == false)
                                return true;
                        }

                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDownRight(prevRow, ChessBoard::switchRow(prevY + (80.0 * i)), prevCol, ChessBoard::switchCol(prevX + (80.0 * i)), chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = -4;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(chessboard) == false)
                                return true;
                        }

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDownLeft(prevRow, ChessBoard::switchRow(prevY + (80.0 * i)), prevCol, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = -4;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(chessboard) == false)
                                return true;
                        }

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUpLeft(prevRow, ChessBoard::switchRow(prevY - (80.0 * i)), prevCol, ChessBoard::switchCol(prevX - (80.0 * i)), chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = -4;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(chessboard) == false)
                                return true;
                        }
                }
            }
    }

    return false;
}

bool Bishop::canMoveBishop(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
    if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
        return false;

    if (cb[startRow][startCol] == 4)
    {
        for (int i = 1; i < 8; i++)
        {
            if (destRow == (startRow - i) && destCol == (startCol + i))
                if (ChessBoard::occupiedUpRight(startRow, destRow - 1, startCol, destCol + 1, cb) == false)
                {
                    cb[destRow][destCol] = 4;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 4;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 4;
                        return false;
                    }
                }

            if (destRow == (startRow + i) && destCol == (startCol + i))
                if (ChessBoard::occupiedDownRight(startRow, destRow + 1, startCol, destCol + 1, cb) == false)
                {
                    cb[destRow][destCol] = 4;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 4;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 4;
                        return false;
                    }
                }

            if (destRow == (startRow + i) && destCol == (startCol - i))
                if (ChessBoard::occupiedDownLeft(startRow, destRow + 1, startCol, destCol - 1, cb) == false)
                {
                    cb[destRow][destCol] = 4;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 4;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 4;
                        return false;
                    }
                }

            if (destRow == (startRow - i) && destCol == (startCol - i))
                if (ChessBoard::occupiedUpLeft(startRow, destRow - 1, startCol, destCol - 1, cb) == false)
                {
                    cb[destRow][destCol] = 4;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 4;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 4;
                        return false;
                    }
                }

        }
    }

    if (cb[startRow][startCol] == -4)
    {
        for (int i = 1; i < 8; i++)
        {
            if (destRow == (startRow - i) && destCol == (startCol + i))
                if (ChessBoard::occupiedUpRight(startRow, destRow - 1, startCol, destCol + 1, cb) == false)
                {
                    cb[destRow][destCol] = -4;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckBlack(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -4;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -4;
                        return false;
                    }
                }

            if (destRow == (startRow + i) && destCol == (startCol + i))
                if (ChessBoard::occupiedDownRight(startRow, destRow + 1, startCol, destCol + 1, cb) == false)
                {
                    cb[destRow][destCol] = -4;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckBlack(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -4;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -4;
                        return false;
                    }
                }

            if (destRow == (startRow + i) && destCol == (startCol - i))
                if (ChessBoard::occupiedDownLeft(startRow, destRow + 1, startCol, destCol - 1, cb) == false)
                {
                    cb[destRow][destCol] = -4;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckBlack(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -4;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -4;
                        return false;
                    }
                }

            if (destRow == (startRow - i) && destCol == (startCol - i))
                if (ChessBoard::occupiedUpLeft(startRow, destRow - 1, startCol, destCol - 1, cb) == false)
                {
                    cb[destRow][destCol] = -4;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckBlack(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -4;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -4;
                        return false;
                    }
                }

        }
    }

    return false;

}

bool Bishop::canCaptureBishop(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
    if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
        return false;

    int value = cb[destRow][destCol];

    if (cb[startRow][startCol] == 4)
    {
        for (int i = 1; i < 8; i++)
        {
            if (destRow == (startRow - i) && destCol == (startCol + i))
                if (ChessBoard::occupiedUpRight(startRow, destRow, startCol, destCol, cb) == false)
                    if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
                    {
                        cb[destRow][destCol] = 4;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckWhite(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 4;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 4;
                            return false;
                        }
                    }

            if (destRow == (startRow + i) && destCol == (startCol + i))
                if (ChessBoard::occupiedDownRight(startRow, destRow, startCol, destCol, cb) == false)
                    if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
                    {
                        cb[destRow][destCol] = 4;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckWhite(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 4;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 4;
                            return false;
                        }
                    }

            if (destRow == (startRow + i) && destCol == (startCol - i))
                if (ChessBoard::occupiedDownLeft(startRow, destRow, startCol, destCol, cb) == false)
                    if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
                    {
                        cb[destRow][destCol] = 4;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckWhite(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 4;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 4;
                            return false;
                        }
                    }

            if (destRow == (startRow - i) && destCol == (startCol - i))
                if (ChessBoard::occupiedUpLeft(startRow, destRow, startCol, destCol, cb) == false)
                    if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
                    {
                        cb[destRow][destCol] = 4;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckWhite(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 4;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 4;
                            return false;
                        }
                    }

        }
    }


    if (cb[startRow][startCol] == -4)
    {
        for (int i = 1; i < 8; i++)
        {
            if (destRow == (startRow - i) && destCol == (startCol + i))
                if (ChessBoard::occupiedUpRight(startRow, destRow, startCol, destCol, cb) == false)
                    if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
                    {
                        cb[destRow][destCol] = -4;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckBlack(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = -4;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = -4;
                            return false;
                        }
                    }

            if (destRow == (startRow + i) && destCol == (startCol + i))
                if (ChessBoard::occupiedDownRight(startRow, destRow, startCol, destCol, cb) == false)
                    if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
                    {
                        cb[destRow][destCol] = -4;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckBlack(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = -4;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = -4;
                            return false;
                        }
                    }

            if (destRow == (startRow + i) && destCol == (startCol - i))
                if (ChessBoard::occupiedDownLeft(startRow, destRow, startCol, destCol, cb) == false)
                    if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
                    {
                        cb[destRow][destCol] = -4;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckBlack(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = -4;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = -4;
                            return false;
                        }
                    }

            if (destRow == (startRow - i) && destCol == (startCol - i))
                if (ChessBoard::occupiedUpLeft(startRow, destRow, startCol, destCol, cb) == false)
                    if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
                    {
                        cb[destRow][destCol] = -4;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckBlack(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = -4;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = -4;
                            return false;
                        }
                    }

        }
    }

    return false;
}
