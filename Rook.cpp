#include "Rook.h"

Rook::Rook()
{

}

bool Rook::rookMove(Piece *piece, QList<QGraphicsItem*> collider, int chessboard[8][8]) 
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

            if (nextSquare == QPointF(prevX, prevY - (80.0 * i)))
                if (ChessBoard::occupiedUp(row, ChessBoard::switchRow(prevY - (80.0 * i)), col, chessboard) == false)
                    return true;

            if (nextSquare == QPointF(prevX, prevY + (80.0 * i)))
                if (ChessBoard::occupiedDown(row, ChessBoard::switchRow(prevY + (80.0 * i)), col, chessboard) == false)
                    return true;

            if (nextSquare == QPointF(prevX - (80.0 * i), prevY))
                if (ChessBoard::occupiedLeft(col, ChessBoard::switchCol(prevX - (80.0 * i)), row, chessboard) == false)
                    return true;


            if (nextSquare == QPointF(prevX + (80.0 * i), prevY))
                if (ChessBoard::occupiedRight(col, ChessBoard::switchCol(prevX + (80.0 * i)), row, chessboard) == false)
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

            if (nextSquare == QPointF(prevX, prevY - (80.0 * i)))
                if (ChessBoard::occupiedUp(prevRow, ChessBoard::switchRow(prevY - (80.0 * i)), prevCol, chessboard) == false)
                {
                    if (piece->getPieceName() == "W_Rook")
                    {
                        chessboard[nextRow][nextCol] = 5;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(chessboard) == false)
                            return true;
                    }
                    else
                    {
                        chessboard[nextRow][nextCol] = -5;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(chessboard) == false)
                            return true;
                    }
                }

            if (nextSquare == QPointF(prevX, prevY + (80.0 * i)))
                if (ChessBoard::occupiedDown(prevRow, ChessBoard::switchRow(prevY + (80.0 * i)), prevCol, chessboard) == false)
                {
                    if (piece->getPieceName() == "W_Rook")
                    {
                        chessboard[nextRow][nextCol] = 5;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(chessboard) == false)
                            return true;
                    }
                    else
                    {
                        chessboard[nextRow][nextCol] = -5;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(chessboard) == false)
                            return true;
                    }
                }

            if (nextSquare == QPointF(prevX - (80.0 * i), prevY))
                if (ChessBoard::occupiedLeft(prevCol, ChessBoard::switchCol(prevX - (80.0 * i)), prevRow, chessboard) == false)
                {
                    if (piece->getPieceName() == "W_Rook")
                    {
                        chessboard[nextRow][nextCol] = 5;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(chessboard) == false)
                            return true;
                    }
                    else
                    {
                        chessboard[nextRow][nextCol] = -5;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(chessboard) == false)
                            return true;
                    }
                }


            if (nextSquare == QPointF(prevX + (80.0 * i), prevY))
                if (ChessBoard::occupiedRight(prevCol, ChessBoard::switchCol(prevX + (80.0 * i)), prevRow, chessboard) == false)
                {
                    if (piece->getPieceName() == "W_Rook")
                    {
                        chessboard[nextRow][nextCol] = 5;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(chessboard) == false)
                            return true;
                    }
                    else
                    {
                        chessboard[nextRow][nextCol] = -5;
                        chessboard[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(chessboard) == false)
                            return true;
                    }
                }

        }
        
    }

    return false;
}

bool Rook::rookCapture(Piece *piece, Piece *collider, int chessboard[8][8])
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

        if (piece->getPieceName() == "W_Rook")
            if (colliderColor == "black")
            {
                if (collider->getPieceName() == "B_King")
                    return false;

                for (int i = 1; i < 9; i++)
                {

                    if (nextSquare == QPointF(prevX, prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUp(row, ChessBoard::switchRow(prevY - (80.0 * i)), col, chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX, prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDown(row, ChessBoard::switchRow(prevY + (80.0 * i)), col, chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY))
                        if (ChessBoard::occupiedLeft(col, ChessBoard::switchCol(prevX - (80.0 * i)), row, chessboard) == false)
                            return true;


                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY))
                        if (ChessBoard::occupiedRight(col, ChessBoard::switchCol(prevX + (80.0 * i)), row, chessboard) == false)
                            return true;

                }
            }

        if (piece->getPieceName() == "B_Rook")
            if (colliderColor == "white")
            {
                if (collider->getPieceName() == "W_King")
                    return false;

                for (int i = 1; i < 9; i++)
                {

                    if (nextSquare == QPointF(prevX, prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUp(row, ChessBoard::switchRow(prevY - (80.0 * i)), col, chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX, prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDown(row, ChessBoard::switchRow(prevY + (80.0 * i)), col, chessboard) == false)
                            return true;

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY))
                        if (ChessBoard::occupiedLeft(col, ChessBoard::switchCol(prevX - (80.0 * i)), row, chessboard) == false)
                            return true;


                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY))
                        if (ChessBoard::occupiedRight(col, ChessBoard::switchCol(prevX + (80.0 * i)), row, chessboard) == false)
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

        if (piece->getPieceName() == "W_Rook")
            if (colliderColor == "black")
            {
                if (collider->getPieceName() == "B_King")
                    return false;

                for (int i = 1; i < 9; i++)
                {

                    if (nextSquare == QPointF(prevX, prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUp(prevRow, ChessBoard::switchRow(prevY - (80.0 * i)), prevCol, chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = 5;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(chessboard) == false)
                                return true;
                        }
                            

                    if (nextSquare == QPointF(prevX, prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDown(prevRow, ChessBoard::switchRow(prevY + (80.0 * i)), prevCol, chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = 5;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(chessboard) == false)
                                return true;
                        }

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY))
                        if (ChessBoard::occupiedLeft(prevCol, ChessBoard::switchCol(prevX - (80.0 * i)), prevRow, chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = 5;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(chessboard) == false)
                                return true;
                        }


                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY))
                        if (ChessBoard::occupiedRight(prevCol, ChessBoard::switchCol(prevX + (80.0 * i)), prevRow, chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = 5;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(chessboard) == false)
                                return true;
                        }

                }
            }

        if (piece->getPieceName() == "B_Rook")
            if (colliderColor == "white")
            {
                if (collider->getPieceName() == "W_King")
                    return false;

                for (int i = 1; i < 9; i++)
                {

                    if (nextSquare == QPointF(prevX, prevY - (80.0 * i)))
                        if (ChessBoard::occupiedUp(prevRow, ChessBoard::switchRow(prevY - (80.0 * i)), prevCol, chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = -5;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(chessboard) == false)
                                return true;
                        }

                    if (nextSquare == QPointF(prevX, prevY + (80.0 * i)))
                        if (ChessBoard::occupiedDown(prevRow, ChessBoard::switchRow(prevY + (80.0 * i)), prevCol, chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = -5;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(chessboard) == false)
                                return true;
                        }

                    if (nextSquare == QPointF(prevX - (80.0 * i), prevY))
                        if (ChessBoard::occupiedLeft(prevCol, ChessBoard::switchCol(prevX - (80.0 * i)), prevRow, chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = -5;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(chessboard) == false)
                                return true;
                        }


                    if (nextSquare == QPointF(prevX + (80.0 * i), prevY))
                        if (ChessBoard::occupiedRight(prevCol, ChessBoard::switchCol(prevX + (80.0 * i)), prevRow, chessboard) == false)
                        {
                            chessboard[nextRow][nextCol] = -5;
                            chessboard[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(chessboard) == false)
                                return true;
                        }

                }
            }


    }

    return false;
}

bool Rook::canMoveRook(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
    if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
        return false;


    if (cb[startRow][startCol] == 5)
    {
        for (int i = 1; i < 8; i++)
        {
            if (destRow == (startRow - i) && destCol == startCol)
                if (ChessBoard::occupiedUp(startRow, destRow - 1, destCol, cb) == false)
                {
                    cb[destRow][destCol] = 5;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 5;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 5;
                        return false;
                    }
                }

            if (destRow == (startRow + i) && destCol == startCol)
                if (ChessBoard::occupiedDown(startRow, destRow + 1, destCol, cb) == false)
                {
                    cb[destRow][destCol] = 5;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 5;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 5;
                        return false;
                    }
                }

            if (destRow == startRow && destCol == (startCol - i))
                if (ChessBoard::occupiedLeft(startCol, destCol - 1, destRow, cb) == false)
                {
                    cb[destRow][destCol] = 5;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 5;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 5;
                        return false;
                    }
                }

            if (destRow == startRow && destCol == (startCol + i))
                if (ChessBoard::occupiedRight(startCol, destCol + 1, destRow, cb) == false)
                {
                    cb[destRow][destCol] = 5;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 5;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 5;
                        return false;
                    }
                }

        }
    }

    if (startRow <8 && startRow>-1 && startCol<8 && startCol>-1)
        if (cb[startRow][startCol] == -5)
        {
            for (int i = 1; i < 8; i++)
            {
                if (destRow == (startRow - i) && destCol == startCol)
                    if (ChessBoard::occupiedUp(startRow, destRow - 1, destCol, cb) == false)
                    {
                        cb[destRow][destCol] = -5;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckBlack(cb) == false)
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -5;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -5;
                            return false;
                        }
                    }

                if (destRow == (startRow + i) && destCol == startCol)
                    if (ChessBoard::occupiedDown(startRow, destRow + 1, destCol, cb) == false)
                    {
                        cb[destRow][destCol] = -5;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckBlack(cb) == false)
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -5;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -5;
                            return false;
                        }
                    }

                if (destRow == startRow && destCol == (startCol - i))
                    if (ChessBoard::occupiedLeft(startCol, destCol - 1, destRow, cb) == false)
                    {
                        cb[destRow][destCol] = -5;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckBlack(cb) == false)
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -5;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -5;
                            return false;
                        }
                    }

                if (destRow == startRow && destCol == (startCol + i))
                    if (ChessBoard::occupiedRight(startCol, destCol + 1, destRow, cb) == false)
                    {
                        cb[destRow][destCol] = -5;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckBlack(cb) == false)
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -5;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -5;
                            return false;
                        }
                    }

            }
        }

    return false;
}

bool Rook::canCaptureRook(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
    if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
        return false;

    int value = cb[destRow][destCol];

    if (cb[startRow][startCol] == 5)
    {
        for (int i = 1; i < 8; i++)
        {
            if (destRow == (startRow - i) && destCol == startCol)
                if (ChessBoard::occupiedUp(startRow, destRow, destCol, cb) == false)
                    if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
                    {
                        cb[destRow][destCol] = 5;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckWhite(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 5;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 5;
                            return false;
                        }
                    }

            if (destRow == (startRow + i) && destCol == startCol)
                if (ChessBoard::occupiedDown(startRow, destRow, destCol, cb) == false)
                    if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
                    {
                        cb[destRow][destCol] = 5;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckWhite(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 5;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 5;
                            return false;
                        }

                    }

            if (destRow == startRow && destCol == (startCol - i))
                if (ChessBoard::occupiedLeft(startCol, destCol, destRow, cb) == false)
                    if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
                    {
                        cb[destRow][destCol] = 5;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckWhite(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 5;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 5;
                            return false;
                        }
                    }

            if (destRow == startRow && destCol == (startCol + i))
                if (ChessBoard::occupiedRight(startCol, destCol, destRow, cb) == false)
                    if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
                    {
                        cb[destRow][destCol] = 5;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckWhite(cb) == false)
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 5;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = value;
                            cb[startRow][startCol] = 5;
                            return false;
                        }
                    }
        }
    }

    if (startRow <8 && startRow>-1 && startCol<8 && startCol>-1)
        if (cb[startRow][startCol] == -5)
        {
            for (int i = 1; i < 8; i++)
            {
                if (destRow == (startRow - i) && destCol == startCol)
                    if (ChessBoard::occupiedUp(startRow, destRow, destCol, cb) == false)
                        if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
                        {
                            cb[destRow][destCol] = -5;
                            cb[startRow][startCol] = 0;

                            if (ChessBoard::underCheckBlack(cb) == false)
                            {
                                cb[destRow][destCol] = value;
                                cb[startRow][startCol] = -5;
                                return true;
                            }
                            else
                            {
                                cb[destRow][destCol] = value;
                                cb[startRow][startCol] = -5;
                                return false;
                            }
                        }

                if (destRow == (startRow + i) && destCol == startCol)
                    if (ChessBoard::occupiedDown(startRow, destRow, destCol, cb) == false)
                        if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
                        {
                            cb[destRow][destCol] = -5;
                            cb[startRow][startCol] = 0;

                            if (ChessBoard::underCheckBlack(cb) == false)
                            {
                                cb[destRow][destCol] = value;
                                cb[startRow][startCol] = -5;
                                return true;
                            }
                            else
                            {
                                cb[destRow][destCol] = value;
                                cb[startRow][startCol] = -5;
                                return false;
                            }

                        }

                if (destRow == startRow && destCol == (startCol - i))
                    if (ChessBoard::occupiedLeft(startCol, destCol, destRow, cb) == false)
                        if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
                        {
                            cb[destRow][destCol] = -5;
                            cb[startRow][startCol] = 0;

                            if (ChessBoard::underCheckBlack(cb) == false)
                            {
                                cb[destRow][destCol] = value;
                                cb[startRow][startCol] = -5;
                                return true;
                            }
                            else
                            {
                                cb[destRow][destCol] = value;
                                cb[startRow][startCol] = -5;
                                return false;
                            }
                        }

                if (destRow == startRow && destCol == (startCol + i))
                    if (ChessBoard::occupiedRight(startCol, destCol, destRow, cb) == false)
                        if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
                        {
                            cb[destRow][destCol] = -5;
                            cb[startRow][startCol] = 0;

                            if (ChessBoard::underCheckBlack(cb) == false)
                            {
                                cb[destRow][destCol] = value;
                                cb[startRow][startCol] = -5;
                                return true;
                            }
                            else
                            {
                                cb[destRow][destCol] = value;
                                cb[startRow][startCol] = -5;
                                return false;
                            }
                        }
            }
        }

    return false;
}
