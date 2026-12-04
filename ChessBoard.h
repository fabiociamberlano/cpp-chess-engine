#pragma once
#include "Piece.h"
#include "MainWindow.h"

class ChessBoard
{
    public:
        ChessBoard();
        static void setBoard(QGraphicsScene &scene, Piece* piece[]);
        static void loadBoard(QGraphicsScene& scene, Piece* piece[], int cb[8][8]);
        static QPixmap setImage(int value);
        static QString setName(int value);

        static bool occupiedUp(int start, int end, int col, int chessboard[8][8]);
        static bool occupiedDown(int start, int end, int col, int chessboard[8][8]);
        static bool occupiedLeft(int start, int end, int row, int chessboard[8][8]);
        static bool occupiedRight(int start, int end, int row, int chessboard[8][8]);
        static bool occupiedUpRight(int startRow, int endRow, int startCol, int endCol, int chessboard[8][8]);
        static bool occupiedDownRight(int startRow, int endRow, int startCol, int endCol, int chessboard[8][8]);
        static bool occupiedUpLeft(int startRow, int endRow, int startCol, int endCol, int chessboard[8][8]);
        static bool occupiedDownLeft(int startRow, int endRow, int startCol, int endCol, int chessboard[8][8]);
        
        static int switchRow(int y);
        static int switchCol(int x);
        static int switchX(int col);
        
        static bool underCheck(int cb[8][8]);
        static bool underCheckWhite(int cb[8][8]);
        static bool underCheckBlack(int cb[8][8]);

    public:
        static bool newLine(const int &square);
        static void setSquares(QGraphicsScene &scene);
};