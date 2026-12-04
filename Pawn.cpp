#include "Pawn.h"

Pawn::Pawn()
{

}

bool Pawn::pawnMove(Piece *piece, QGraphicsItem *collider, int chessboard [8][8]) 
{

    if (ChessBoard::underCheck(chessboard) == false)
    {
        int prevX = piece->getPrevPos().x();
        int prevY = piece->getPrevPos().y();
        QPointF nextSquare = collider->pos();

        int row;
        int col;

        row = ChessBoard::switchRow(prevY);
        col = ChessBoard::switchCol(prevX);

        if (piece->getPieceName() == "W_Pawn" && piece->leftStart == false)
        {
            if (nextSquare == QPointF(prevX, prevY - 80.0))
                if (ChessBoard::occupiedUp(row, ChessBoard::switchRow(prevY - 80.0), col, chessboard) == false)
                    return true;

            if (nextSquare == QPointF(prevX, prevY - 160.0))
                if (ChessBoard::occupiedUp(row, ChessBoard::switchRow(prevY - 160.0), col, chessboard) == false)
                    return true;

        }

        if (piece->getPieceName() == "W_Pawn" && nextSquare == QPointF(prevX, prevY - 80.0))
            if (ChessBoard::occupiedUp(row, ChessBoard::switchRow(prevY - 80.0), col, chessboard) == false)
                return true;


        if (piece->getPieceName() == "B_Pawn" && piece->leftStart == false)
        {

            if (nextSquare == QPointF(prevX, prevY + 80.0))
                if (ChessBoard::occupiedDown(row, ChessBoard::switchRow(prevY + 80.0), col, chessboard) == false)
                    return true;

            if (nextSquare == QPointF(prevX, prevY + 160.0))
                if (ChessBoard::occupiedDown(row, ChessBoard::switchRow(prevY + 160.0), col, chessboard) == false)
                    return true;
        }

        if (piece->getPieceName() == "B_Pawn" && nextSquare == QPointF(prevX, prevY + 80.0))
            if (ChessBoard::occupiedDown(row, ChessBoard::switchRow(prevY + 80.0), col, chessboard) == false)
                return true;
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

        if (piece->getPieceName() == "W_Pawn" && piece->leftStart == false)
        {
            if (nextSquare == QPointF(prevX, prevY - 80.0))
                if (ChessBoard::occupiedUp(prevRow, ChessBoard::switchRow(prevY - 80.0), prevCol, chessboard) == false)
                {
                    chessboard[nextRow][nextCol] = 1;
                    chessboard[prevRow][prevCol] = 0;

                    if (ChessBoard::underCheckWhite(chessboard) == false)
                        return true;
                }

            if (nextSquare == QPointF(prevX, prevY - 160.0))
                if (ChessBoard::occupiedUp(prevRow, ChessBoard::switchRow(prevY - 160.0), prevCol, chessboard) == false)
                {
                    chessboard[nextRow][nextCol] = 1;
                    chessboard[prevRow][prevCol] = 0;

                    if (ChessBoard::underCheckWhite(chessboard) == false)
                        return true;
                }

            

        }

        if (piece->getPieceName() == "W_Pawn" && nextSquare == QPointF(prevX, prevY - 80.0))
            if (ChessBoard::occupiedUp(prevRow, ChessBoard::switchRow(prevY - 80.0), prevCol, chessboard) == false)
            {
                chessboard[nextRow][nextCol] = 1;
                chessboard[prevRow][prevCol] = 0;

                if (ChessBoard::underCheckWhite(chessboard) == false)
                    return true;
            }


        if (piece->getPieceName() == "B_Pawn" && piece->leftStart == false)
        {

            if (nextSquare == QPointF(prevX, prevY + 80.0))
                if (ChessBoard::occupiedDown(prevRow, ChessBoard::switchRow(prevY + 80.0), prevCol, chessboard) == false)
                {
                    chessboard[nextRow][nextCol] = -1;
                    chessboard[prevRow][prevCol] = 0;

                    if (ChessBoard::underCheckBlack(chessboard) == false)
                        return true;
                }

            if (nextSquare == QPointF(prevX, prevY + 160.0))
                if (ChessBoard::occupiedDown(prevRow, ChessBoard::switchRow(prevY + 160.0), prevCol, chessboard) == false)
                {
                    chessboard[nextRow][nextCol] = -1;
                    chessboard[prevRow][prevCol] = 0;

                    if (ChessBoard::underCheckBlack(chessboard) == false)
                        return true;
                }
        }

        if (piece->getPieceName() == "B_Pawn" && nextSquare == QPointF(prevX, prevY + 80.0))
            if (ChessBoard::occupiedDown(prevRow, ChessBoard::switchRow(prevY + 80.0), prevCol, chessboard) == false)
            {
                chessboard[nextRow][nextCol] = -1;
                chessboard[prevRow][prevCol] = 0;

                if (ChessBoard::underCheckBlack(chessboard) == false)
                    return true;
            }


        return false;

    }

    return false;
}

bool Pawn::pawnCapture(Piece *piece, Piece *collider, int cb [8][8]) 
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

        if (piece->getPieceName() == "W_Pawn")
            if (colliderColor == "black")
            {
                if (collider->getPieceName() == "B_King")
                    return false;

                if ((nextSquare.x() == prevX + 80.0 || nextSquare.x() == prevX - 80.0) && (nextSquare.y() == prevY - 80.0))
                    return true;
            }

        if (piece->getPieceName() == "B_Pawn")
            if (colliderColor == "white")
            {
                if (collider->getPieceName() == "W_King")
                    return false;

                if ((nextSquare.x() == prevX + 80.0 || nextSquare.x() == prevX - 80.0) && (nextSquare.y() == prevY + 80.0))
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

        if (piece->getPieceName() == "W_Pawn")
            if (colliderColor == "black")
            {
                if (collider->getPieceName() == "B_King")
                    return false;

                if ((nextSquare.x() == prevX + 80.0 || nextSquare.x() == prevX - 80.0) && (nextSquare.y() == prevY - 80.0))
                {
                    cb[nextRow][nextCol] = 1;
                    cb[prevRow][prevCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                        return true;
                    
                }
            }

        if (piece->getPieceName() == "B_Pawn")
            if (colliderColor == "white")
            {
                if (collider->getPieceName() == "W_King")
                    return false;

                if ((nextSquare.x() == prevX + 80.0 || nextSquare.x() == prevX - 80.0) && (nextSquare.y() == prevY + 80.0))
                {
                    cb[nextRow][nextCol] = -1;
                    cb[prevRow][prevCol] = 0;

                    if (ChessBoard::underCheckBlack(cb) == false)
                        return true;
                }
                    
            }

    }

    return false;
}

bool Pawn::canMovePawn(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
    if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
        return false;

    if (cb[startRow][startCol] == 1)
    {
        if (destRow == (startRow - 2) && destCol == startCol)
            if (ChessBoard::occupiedUp(startRow, destRow - 1, destCol, cb) == false)
                if (startRow == 6)
                {
                    cb[destRow][destCol] = 1;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckWhite(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 1;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = 1;
                        return false;
                    }
                }


        if (destRow == (startRow - 1) && destCol == startCol)
            if (ChessBoard::occupiedUp(startRow, destRow - 1, destCol, cb) == false)
            {
                cb[destRow][destCol] = 1;
                cb[startRow][startCol] = 0;

                if (ChessBoard::underCheckWhite(cb) == false)
                {
                    cb[destRow][destCol] = 0;
                    cb[startRow][startCol] = 1;
                    return true;
                }
                else
                {
                    cb[destRow][destCol] = 0;
                    cb[startRow][startCol] = 1;
                    return false;
                }
            }

    }

    if (startRow <8 && startRow>-1 && startCol<8 && startCol>-1)
        if (cb[startRow][startCol] == -1)
        {
            if (destRow == (startRow + 2) && destCol == startCol)
                if (ChessBoard::occupiedDown(startRow, destRow + 1, destCol, cb) == false)
                    if (startRow == 1)
                    {
                        cb[destRow][destCol] = -1;
                        cb[startRow][startCol] = 0;

                        if (ChessBoard::underCheckBlack(cb) == false)
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -1;
                            return true;
                        }
                        else
                        {
                            cb[destRow][destCol] = 0;
                            cb[startRow][startCol] = -1;
                            return false;
                        }
                    }


            if (destRow == (startRow + 1) && destCol == startCol)
                if (ChessBoard::occupiedDown(startRow, destRow + 1, destCol, cb) == false)
                {
                    cb[destRow][destCol] = -1;
                    cb[startRow][startCol] = 0;

                    if (ChessBoard::underCheckBlack(cb) == false)
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -1;
                        return true;
                    }
                    else
                    {
                        cb[destRow][destCol] = 0;
                        cb[startRow][startCol] = -1;
                        return false;
                    }
                }

        }

    return false;
}

bool Pawn::canCapturePawn(int startRow, int startCol, int destRow, int destCol, int cb[8][8])
{
    if (destRow > 7 || destRow < 0 || destCol > 7 || destCol < 0)
        return false;

    int value = cb[destRow][destCol];

    if (cb[startRow][startCol] == 1)
    {
        if (destRow == (startRow - 1) && (destCol == (startCol + 1) || destCol == (startCol - 1)))
            if (cb[destRow][destCol] == -1 || cb[destRow][destCol] == -3 || cb[destRow][destCol] == -4 || cb[destRow][destCol] == -5 || cb[destRow][destCol] == -9)
            {
                cb[destRow][destCol] = 1;
                cb[startRow][startCol] = 0;

                if (ChessBoard::underCheckWhite(cb) == false)
                {
                    cb[destRow][destCol] = value;
                    cb[startRow][startCol] = 1;
                    return true;
                }
                else
                {
                    cb[destRow][destCol] = value;
                    cb[startRow][startCol] = 1;
                    return false;
                }

            }
    }


    if (cb[startRow][startCol] == -1)
    {
        if (destRow == (startRow + 1) && (destCol == (startCol + 1) || destCol == (startCol - 1)))
            if (cb[destRow][destCol] == 1 || cb[destRow][destCol] == 3 || cb[destRow][destCol] == 4 || cb[destRow][destCol] == 5 || cb[destRow][destCol] == 9)
            {
                cb[destRow][destCol] = -1;
                cb[startRow][startCol] = 0;

                if (ChessBoard::underCheckBlack(cb) == false)
                {
                    cb[destRow][destCol] = value;
                    cb[startRow][startCol] = -1;
                    return true;
                }
                else
                {
                    cb[destRow][destCol] = value;
                    cb[startRow][startCol] = -1;
                    return false;
                }

            }
    }

    return false;
}
