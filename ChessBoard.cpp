#include "Chessboard.h"
#include "King.h"
#include <iostream>

//1 = w_pawn, 2 = w_king, 3 = w_knight, 4 = w_bishop, 5 = w_rook, 9 = w_queen
//-1 = b_pawn, -2 = b_king, -3 = b_knight, -4 = b_bishop, -5 = b_rook, -9 = b_queen
//0 = empty
int defaultBoardState[8][8] = { {-5,-3,-4,-9,-2,-4,-3,-5},
                                {-1,-1,-1,-1,-1,-1,-1,-1},
                                { 0, 0, 0, 0, 0, 0, 0, 0},
                                { 0, 0, 0, 0, 0, 0, 0, 0},
                                { 0, 0, 0, 0, 0, 0, 0, 0},
                                { 0, 0, 0, 0, 0, 0, 0, 0},
                                { 1, 1, 1, 1, 1, 1, 1, 1},
                                { 5, 3, 4, 9, 2, 4, 3, 5} };


ChessBoard::ChessBoard()
{

}

bool ChessBoard::newLine(const int &squareN)
{
    if (squareN == 8 || squareN == 16 || squareN == 24 || squareN == 32 || squareN == 40 || squareN== 48 || squareN == 56 || squareN == 64)
    {
        return true;
    }
    return false;
}

void ChessBoard::setSquares(QGraphicsScene &scene)
{
    QGraphicsRectItem *rectItem = nullptr;
 
    int prevX = 0;
    int prevY = 0;
    QBrush prevBrush;
    QRect square[64];

    for (int i=0; i<64; i++) 
    {
        square[i].setWidth(80);
        square[i].setHeight(80);

        if (i == 0) 
        {
            rectItem = scene.addRect(square[i]);
            rectItem->setPos(-200, -200);
            rectItem->setBrush(QBrush(QColor(255, 255, 230)));
            prevX = rectItem->x();
            prevY = rectItem->y();
            prevBrush = rectItem->brush();
            continue;
        }
        
        if (newLine(i) == true) 
        {
            rectItem = scene.addRect(square[i]);
            rectItem->setPos(-200, prevY + 80.0);

            if (prevBrush == QBrush(QColor(255, 255, 230))) 
            {
                rectItem->setBrush(QBrush(QColor(255, 255, 230)));
            }
            else 
            {
                rectItem->setBrush(QBrush(QColor(118, 150, 86)));
            }
            prevX = rectItem->x();
            prevY = rectItem->y();
            prevBrush = rectItem->brush();
            continue;
        }

        rectItem = scene.addRect(square[i]);
        rectItem->setPos(prevX + 80.0, prevY);

        if (prevBrush == QBrush(QColor(255, 255, 230))) 
        {
            rectItem->setBrush(QBrush(QColor(118, 150, 86)));
        }
        else 
        {
            rectItem->setBrush(QBrush(QColor(255, 255, 230)));
        }
        prevX = rectItem->x();
        prevY = rectItem->y();
        prevBrush = rectItem->brush();
    }
}


void ChessBoard::setBoard(QGraphicsScene &scene, Piece* piece[])
{
    setSquares(scene);
      
    int prevX = 0;
    int prevY = 0;

    for (int i=0; i<32; i++) 
    {
        piece[i]->setPieceScene(&scene);
    }
    
    for (int i=0; i<8; i++) 
    {
        piece[i]->setPieceName("W_Pawn");
        piece[i]->setPixmap(QPixmap(":/images/pawn_w.svg").scaled(80, 80));

        if (i == 0) 
        {
            piece[i]->setPos(-200, 280);
            prevX = piece[i]->x();
            prevY = piece[i]->y();
            scene.addItem(piece[i]);
            continue;
        }

        piece[i]->setPos(prevX + 80.0, prevY);
        prevX = piece[i]->x();
        prevY = piece[i]->y();
        scene.addItem(piece[i]);
    }
    
    piece[8]->setPixmap(QPixmap(":/images/rook_w.svg").scaled(80, 80));
    piece[8]->setPos(-200, 360);
    piece[8]->setPieceName("W_Rook");
    scene.addItem(piece[8]);

    piece[9]->setPixmap(QPixmap(":/images/rook_w.svg").scaled(80, 80));
    piece[9]->setPos(360, 360);
    piece[9]->setPieceName("W_Rook");
    scene.addItem(piece[9]);

    piece[10]->setPixmap(QPixmap(":/images/knight_w.svg").scaled(80, 80));
    piece[10]->setPos(-120, 360);
    piece[10]->setPieceName("W_Knight");
    scene.addItem(piece[10]);

    piece[11]->setPixmap(QPixmap(":/images/knight_w.svg").scaled(80, 80));
    piece[11]->setPos(280, 360);
    piece[11]->setPieceName("W_Knight");
    scene.addItem(piece[11]);

    piece[12]->setPixmap(QPixmap(":/images/bishop_w.svg").scaled(80, 80));
    piece[12]->setPos(-40, 360);
    piece[12]->setPieceName("W_Bishop");
    scene.addItem(piece[12]);

    piece[13]->setPixmap(QPixmap(":/images/bishop_w.svg").scaled(80, 80));
    piece[13]->setPos(200, 360);
    piece[13]->setPieceName("W_Bishop");
    scene.addItem(piece[13]);

    piece[14]->setPixmap(QPixmap(":/images/king_w.svg").scaled(80, 80));
    piece[14]->setPos(120, 360);
    piece[14]->setPieceName("W_King");
    scene.addItem(piece[14]);

    piece[15]->setPixmap(QPixmap(":/images/queen_w.svg").scaled(80, 80));
    piece[15]->setPos(40, 360);
    piece[15]->setPieceName("W_Queen");
    scene.addItem(piece[15]);

    
    for (int i = 16; i < 24; i++)
    {
        piece[i]->setPixmap(QPixmap(":/images/pawn_b.svg").scaled(80, 80));
        piece[i]->setPieceName("B_Pawn");

        if (i == 16)
        {
            piece[i]->setPos(-200, -120);
            prevX = piece[i]->x();
            prevY = piece[i]->y();
            scene.addItem(piece[i]);
            continue;
        }

        piece[i]->setPos(prevX + 80.0, prevY);
        prevX = piece[i]->x();
        prevY = piece[i]->y();
        scene.addItem(piece[i]);
    }
   
    piece[24]->setPixmap(QPixmap(":/images/rook_b.svg").scaled(80, 80));
    piece[24]->setPos(-200, -200);
    piece[24]->setPieceName("B_Rook");
    scene.addItem(piece[24]);

    piece[25]->setPixmap(QPixmap(":/images/rook_b.svg").scaled(80, 80));
    piece[25]->setPos(360, -200);
    piece[25]->setPieceName("B_Rook");
    scene.addItem(piece[25]);

    piece[26]->setPixmap(QPixmap(":/images/knight_b.svg").scaled(80, 80));
    piece[26]->setPos(-120, -200);
    piece[26]->setPieceName("B_Knight");
    scene.addItem(piece[26]);

    piece[27]->setPixmap(QPixmap(":/images/knight_b.svg").scaled(80, 80));
    piece[27]->setPos(280, -200);
    piece[27]->setPieceName("B_Knight");
    scene.addItem(piece[27]);

    piece[28]->setPixmap(QPixmap(":/images/bishop_b.svg").scaled(80, 80));
    piece[28]->setPos(-40, -200);
    piece[28]->setPieceName("B_Bishop");
    scene.addItem(piece[28]);

    piece[29]->setPixmap(QPixmap(":/images/bishop_b.svg").scaled(80, 80));
    piece[29]->setPos(200, -200);
    piece[29]->setPieceName("B_Bishop");
    scene.addItem(piece[29]);

    piece[30]->setPixmap(QPixmap(":/images/king_b.svg").scaled(80, 80));
    piece[30]->setPos(120, -200);
    piece[30]->setPieceName("B_King");
    scene.addItem(piece[30]);

    piece[31]->setPixmap(QPixmap(":/images/queen_b.svg").scaled(80, 80));
    piece[31]->setPos(40, -200);
    piece[31]->setPieceName("B_Queen");
    scene.addItem(piece[31]);
    
}

void ChessBoard::loadBoard(QGraphicsScene& scene, Piece *piece[], int cb[8][8])
{
    setSquares(scene);

    for (int i = 0; i < 32; i++)
    {
        piece[i]->setPieceScene(&scene);
    }

    int k = 0;
    int z = 16;

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (cb[i][j] == 0)
                continue;
            else if(cb[i][j] == 1 || cb[i][j] == 2 || cb[i][j] == 3 || cb[i][j] == 4 || cb[i][j] == 5 || cb[i][j] == 9)
            {
                piece[k]->setPixmap(setImage(cb[i][j]).scaled(80, 80));
                piece[k]->setPos(switchX(j), switchX(i));
                piece[k]->setPrevPos(piece[k]->pos());
                piece[k]->setPieceName(setName(cb[i][j]));
                scene.addItem(piece[k]);
                //std::cout << "Pezzo " << k << " coordinate " << piece[k]->x() << " " << piece[k]->y() << " \n";
                k++;                
            }

            else if(cb[i][j] == -1 || cb[i][j] == -2 || cb[i][j] == -3 || cb[i][j] == -4 || cb[i][j] == -5 || cb[i][j] == -9)
            {
                piece[z]->setPixmap(setImage(cb[i][j]).scaled(80, 80));
                piece[z]->setPos(switchX(j), switchX(i));
                piece[z]->setPrevPos(piece[z]->pos());
                piece[z]->setPieceName(setName(cb[i][j]));
                scene.addItem(piece[z]);
                //std::cout << "Pezzo " << z << " coordinate " << piece[z]->x() << " " << piece[z]->y() << " \n";
                z++;
            }
        }
    }

}


QPixmap ChessBoard::setImage(int value)
{
    if (value == 1)
        return QPixmap(":/images/pawn_w.svg");
    if (value == 2)
        return QPixmap(":/images/king_w.svg");
    if (value == 3)
        return QPixmap(":/images/knight_w.svg");
    if (value == 4)
        return QPixmap(":/images/bishop_w.svg");
    if (value == 5)
        return QPixmap(":/images/rook_w.svg");
    if (value == 9)
        return QPixmap(":/images/queen_w.svg");
    if (value == -1)
        return QPixmap(":/images/pawn_b.svg");
    if (value == -2)
        return QPixmap(":/images/king_b.svg");
    if (value == -3)
        return QPixmap(":/images/knight_b.svg");
    if (value == -4)
        return QPixmap(":/images/bishop_b.svg");
    if (value == -5)
        return QPixmap(":/images/rook_b.svg");
    if (value == -9)
        return QPixmap(":/images/queen_b.svg");
    else
        return nullptr;
}

QString ChessBoard::setName(int value)
{
    if (value == 1)
        return "W_Pawn";
    if (value == 2)
        return "W_King";
    if (value == 3)
        return "W_Knight";
    if (value == 4)
        return "W_Bishop";
    if (value == 5)
        return "W_Rook";
    if (value == 9)
        return "W_Queen";
    if (value == -1)
        return "B_Pawn";
    if (value == -2)
        return "B_King";
    if (value == -3)
        return "B_Knight";
    if (value == -4)
        return "B_Bishop";
    if (value == -5)
        return "B_Rook";
    if (value == -9)
        return "B_Queen";
    else
        return nullptr;
}


bool ChessBoard::occupiedUp(int start, int end, int col, int chessboard[8][8])
{

    for (int k = start - 1; k > end; k--)
    {
        if (chessboard[k][col] == 1 || chessboard[k][col] == 2 || chessboard[k][col] == 3 || chessboard[k][col] == 4 || chessboard[k][col] == 5 || chessboard[k][col] == 9 ||
            chessboard[k][col] == -1 || chessboard[k][col] == -2 || chessboard[k][col] == -3 || chessboard[k][col] == -4 || chessboard[k][col] == -5 || chessboard[k][col] == -9)
            return true;
    }
    return false;

}

bool ChessBoard::occupiedDown(int start, int end, int col, int chessboard[8][8])
{
    for (int k = start + 1; k < end; k++)
    {
        if (chessboard[k][col] == 1 || chessboard[k][col] == 2 || chessboard[k][col] == 3 || chessboard[k][col] == 4 || chessboard[k][col] == 5 || chessboard[k][col] == 9 ||
            chessboard[k][col] == -1 || chessboard[k][col] == -2 || chessboard[k][col] == -3 || chessboard[k][col] == -4 || chessboard[k][col] == -5 || chessboard[k][col] == -9)
            return true;
    }
    return false;

}

bool ChessBoard::occupiedLeft(int start, int end, int row, int chessboard[8][8])
{
    for (int k = start - 1; k > end; k--)
    {
        if (chessboard[row][k] == 1 || chessboard[row][k] == 2 || chessboard[row][k] == 3 || chessboard[row][k] == 4 || chessboard[row][k] == 5 || chessboard[row][k] == 9 ||
            chessboard[row][k] == -1 || chessboard[row][k] == -2 || chessboard[row][k] == -3 || chessboard[row][k] == -4 || chessboard[row][k] == -5 || chessboard[row][k] == -9)
            return true;
    }
    return false;
}

bool ChessBoard::occupiedRight(int start, int end, int row, int chessboard[8][8])
{
    for (int k = start + 1; k < end; k++)
    {
        if (chessboard[row][k] == 1 || chessboard[row][k] == 2 || chessboard[row][k] == 3 || chessboard[row][k] == 4 || chessboard[row][k] == 5 || chessboard[row][k] == 9 ||
            chessboard[row][k] == -1 || chessboard[row][k] == -2 || chessboard[row][k] == -3 || chessboard[row][k] == -4 || chessboard[row][k] == -5 || chessboard[row][k] == -9)
            return true;
    }
    return false;
}

bool ChessBoard::occupiedUpRight(int startRow, int endRow, int startCol, int endCol, int chessboard[8][8])
{
    
    while (startRow > endRow+1 && startCol < endCol-1)
    {
        if (chessboard[startRow - 1][startCol + 1] == 1 || chessboard[startRow - 1][startCol + 1] == 2 || chessboard[startRow - 1][startCol + 1] == 3 || chessboard[startRow - 1][startCol + 1] == 4 ||
            chessboard[startRow - 1][startCol + 1] == 5 || chessboard[startRow - 1][startCol + 1] == 9 || chessboard[startRow - 1][startCol + 1] == -1 || chessboard[startRow - 1][startCol + 1] == -2 ||
            chessboard[startRow - 1][startCol + 1] == -3 || chessboard[startRow - 1][startCol + 1] == -4 || chessboard[startRow - 1][startCol + 1] == -5 || chessboard[startRow - 1][startCol + 1] == -9)
            return true;
        startRow--;
        startCol++;
    }

    return false;

}

bool ChessBoard::occupiedDownRight(int startRow, int endRow, int startCol, int endCol, int chessboard[8][8])
{
    while (startRow < endRow-1 && startCol < endCol-1)
    {
        if (chessboard[startRow + 1][startCol + 1] == 1 || chessboard[startRow + 1][startCol + 1] == 2 || chessboard[startRow + 1][startCol + 1] == 3 || chessboard[startRow + 1][startCol + 1] == 4 ||
            chessboard[startRow + 1][startCol + 1] == 5 || chessboard[startRow + 1][startCol + 1] == 9 || chessboard[startRow + 1][startCol + 1] == -1 || chessboard[startRow + 1][startCol + 1] == -2 ||
            chessboard[startRow + 1][startCol + 1] == -3 || chessboard[startRow + 1][startCol + 1] == -4 || chessboard[startRow + 1][startCol + 1] == -5 || chessboard[startRow + 1][startCol + 1] == -9)
            return true;
        startRow++;
        startCol++;
    }

    return false;
}

bool ChessBoard::occupiedUpLeft(int startRow, int endRow, int startCol, int endCol, int chessboard[8][8])
{
    while (startRow > endRow + 1 && startCol > endCol + 1)
    {
        if (chessboard[startRow - 1][startCol -1 ] == 1 || chessboard[startRow - 1][startCol - 1] == 2 || chessboard[startRow - 1][startCol - 1] == 3 || chessboard[startRow - 1][startCol - 1] == 4 ||
            chessboard[startRow - 1][startCol - 1] == 5 || chessboard[startRow - 1][startCol - 1] == 9 || chessboard[startRow - 1][startCol - 1] == -1 || chessboard[startRow - 1][startCol - 1] == -2 ||
            chessboard[startRow - 1][startCol - 1] == -3 || chessboard[startRow - 1][startCol - 1] == -4 || chessboard[startRow - 1][startCol - 1] == -5 || chessboard[startRow - 1][startCol - 1] == -9)
            return true;
        startRow--;
        startCol--;
    }

    return false;
}

bool ChessBoard::occupiedDownLeft(int startRow, int endRow, int startCol, int endCol, int chessboard[8][8])
{
    while (startRow < endRow - 1 && startCol > endCol + 1)
    {
        if (chessboard[startRow + 1][startCol - 1] == 1 || chessboard[startRow + 1][startCol - 1] == 2 || chessboard[startRow + 1][startCol - 1] == 3 || chessboard[startRow + 1][startCol - 1] == 4 ||
            chessboard[startRow + 1][startCol - 1] == 5 || chessboard[startRow + 1][startCol - 1] == 9 || chessboard[startRow + 1][startCol - 1] == -1 || chessboard[startRow + 1][startCol - 1] == -2 ||
            chessboard[startRow + 1][startCol - 1] == -3 || chessboard[startRow + 1][startCol - 1] == -4 || chessboard[startRow + 1][startCol - 1] == -5 || chessboard[startRow + 1][startCol - 1] == -9)
            return true;
        startRow++;
        startCol--;
    }

    return false;
}

int ChessBoard::switchRow(int y)
{
    if (y == -200)
        return 0;
    else if (y == -120)
        return 1;
    else if (y == -40)
        return 2;
    else if (y == 40)
        return 3;
    else if (y == 120)
        return 4;
    else if (y == 200)
        return 5;
    else if (y == 280)
        return 6;
    else if (y == 360)
        return 7;
    else
        return -1;
}

int ChessBoard::switchCol(int x)
{
    if (x == -200)
        return 0;
    else if (x == -120)
        return 1;
    else if (x == -40)
        return 2;
    else if (x == 40)
        return 3;
    else if (x == 120)
        return 4;
    else if (x == 200)
        return 5;
    else if (x == 280)
        return 6;
    else if (x == 360)
        return 7;
    else
        return -1;
}

int ChessBoard::switchX(int col)
{
    if (col == 0)
        return -200;
    else if (col == 1)
        return -120;
    else if (col == 2)
        return -40;
    else if (col == 3)
        return 40;
    else if (col == 4)
        return 120;
    else if (col == 5)
        return 200;
    else if (col == 6)
        return 280;
    else if (col == 7)
        return 360;
    else
        return -1;
}


bool ChessBoard::underCheck(int cb[8][8])
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (cb[i][j] == -2) //check black king 
            {
                int startRow = i; 
                int startCol = j;

                for (int k = i; k < 7 ; k++) //checkDownPath
                {
                    if ((cb[k+1][j] == 5 || cb[k+1][j] == 9) && occupiedDown(i, k+1, j, cb) == false)
                        return true;
                }

                for (int k = i; k > 0; k--) //checkUpPath
                {
                    if ( (cb[k-1][j] == 5 || cb[k-1][j] == 9) && occupiedUp(i, k-1, j, cb) == false)
                        return true;
                }

                for (int k = j; k > 0; k--) //checkLeftPath
                {
                    if ( (cb[i][k-1] == 5 || cb[i][k-1] == 9 ) && occupiedLeft(j, k-1, i, cb) == false)
                        return true;
                }

                for (int k = j; k < 7; k++) //checkRightPath
                {
                    if ( (cb[i][k+1] == 5 || cb[i][k+1] == 9) && occupiedRight(j, k+1, i, cb) == false)
                        return true;
                }

                while (startRow > 0 && startCol < 7) //checkUpRightPath
                {
                    if ( (cb[startRow-1][startCol+1] == 4 || cb[startRow-1][startCol+1] == 9) && occupiedUpRight(i,startRow-1,j,startCol+1,cb)==false)
                        return true;
                    startRow--;
                    startCol++;
                }

                startRow = i; startCol = j;
                while (startRow < 7 && startCol < 7) //checkDownRightPath
                {
                    if ( (cb[startRow+1][startCol+1] == 4 || cb[startRow+1][startCol+1] == 9) && occupiedDownRight(i,startRow+1,j,startCol+1,cb)==false )
                        return true;
                    startRow++;
                    startCol++;
                }

                startRow = i; startCol = j;
                while (startRow > 0 && startCol > 0) //checkUpLeftPath
                {
                    if ( (cb[startRow-1][startCol-1] == 4 || cb[startRow-1][startCol-1] == 9) && occupiedUpLeft(i,startRow-1,j,startCol-1,cb)==false)
                        return true;
                    startRow--;
                    startCol--;
                }

                startRow = i; startCol = j;
                while (startRow < 7 && startCol > 0) //checkDownLeftPath
                {
                    if ( (cb[startRow+1][startCol-1] == 4 || cb[startRow+1][startCol-1] == 9) && occupiedDownLeft(i,startRow+1,j,startCol-1,cb)==false)
                        return true;
                    startRow++;
                    startCol--;
                }

                if (j == 0 && i != 7)
                {
                    if (cb[i+1][j+1] == 1) //checkPawn case left
                        return true;
                }

                if (j == 7 && i != 7)
                {
                    if (cb[i+1][j-1] == 1) //checkPawn case right
                        return true;
                }

                if (j != 0 && j != 7 && i != 7)
                {
                    if (cb[i+1][j+1] == 1 || cb[i+1][j-1] == 1) //checkPawn other cases
                        return true;
                }

                if (i == 0 && j == 0) //checkKing case angle up left
                {
                    if (cb[i + 1][j] == 2 || cb[i + 1][j + 1] == 2 || cb[i][j + 1] == 2)
                        return true;
                }

                if (i == 7 && j == 0) //checkKing case angle down left
                {
                    if (cb[i - 1][j] == 2 || cb[i - 1][j + 1] == 2 || cb[i][j + 1] == 2)
                        return true;
                }

                if (i == 0 && j == 7) //checkKing case angle up right
                {
                    if (cb[i][j-1] == 2 || cb[i + 1][j - 1] == 2 || cb[i+1][j] == 2)
                        return true;
                }

                if (i == 7 && j == 7) //checkKing case angle down right
                {
                    if (cb[i-1][j] == 2 || cb[i-1][j-1] == 2 || cb[i][j-1] == 2)
                        return true;
                }

                if (j == 0 && i != 0 && i != 7) //checkKing case left
                {
                    if (cb[i-1][j] == 2 || cb[i+1][j] == 2 || cb[i-1][j + 1] == 2 || cb[i+1][j + 1] == 2 || cb[i][j + 1] == 2)
                        return true;
                }

                if (j == 7 && i != 0 && i != 7) //checkKing case right
                {
                    if (cb[i - 1][j] == 2 || cb[i + 1][j] == 2 || cb[i - 1][j - 1] == 2 || cb[i + 1][j - 1] == 2 || cb[i][j - 1] == 2)
                        return true;
                }

                if (i == 0 && j != 0 && j != 7) //checkKing case up
                {
                    if (cb[i][j-1] == 2 || cb[i][j+1] == 2 || cb[i+1][j - 1] == 2 || cb[i + 1][j + 1] == 2 || cb[i+1][j] == 2)
                        return true;
                }

                if (i == 7 && j != 0 && j != 7) //checkKing case down
                {
                    if (cb[i][j - 1] == 2 || cb[i][j + 1] == 2 || cb[i - 1][j - 1] == 2 || cb[i - 1][j + 1] == 2 || cb[i - 1][j] == 2)
                        return true;
                }

                if (i != 0 && i != 7 && j != 0 && j != 7) //checkKing other cases
                {
                    if (cb[i - 1][j] == 2 || cb[i + 1][j] == 2 || cb[i][j - 1] == 2 || cb[i][j + 1] == 2 ||
                        cb[i - 1][j + 1] == 2 || cb[i - 1][j - 1] == 2 || cb[i + 1][j + 1] == 2 || cb[i + 1][j - 1] == 2)
                            return true;
                }


                //checkKnight

                if (i - 2 > -1 && j + 1 < 8)
                    if (cb[i - 2][j + 1] == 3)
                        return true;

                if (i - 1 > -1 && j + 2 < 8)
                    if (cb[i - 1][j + 2] == 3)
                        return true;

                if (i + 1 < 8 && j + 2 < 8)
                    if (cb[i + 1][j + 2] == 3)
                        return true;

                if (i + 2 < 8 && j + 1 < 8)
                    if (cb[i + 2][j + 1] == 3)
                        return true;

                if (i + 2 < 8 && j - 1 > -1)
                    if (cb[i + 2][j - 1] == 3)
                        return true;

                if (i + 1 < 8 && j - 2 > -1)
                    if (cb[i + 1][j - 2] == 3)
                        return true;

                if (i - 1 > -1 && j - 2 > -1)
                    if (cb[i - 1][j - 2] == 3)
                        return true;

                if (i - 2 > -1 && j - 1 > -1)
                    if (cb[i - 2][j - 1] == 3)
                        return true;

            }

            if (cb[i][j] == 2) //check white king 
            {
                int startRow = i;
                int startCol = j;

                for (int k = i; k < 7; k++) //checkDownPath
                {
                    if ((cb[k+1][j] == -5 || cb[k+1][j] == -9) && occupiedDown(i, k + 1, j, cb) == false)
                        return true;
                }

                for (int k = i; k > 0; k--) //checkUpPath
                {
                    if ((cb[k-1][j] == -5 || cb[k-1][j] == -9) && occupiedUp(i, k - 1, j, cb) == false)
                        return true;
                }

                for (int k = j; k > 0; k--) //checkLeftPath
                {
                    if ((cb[i][k-1] == -5 || cb[i][k-1] == -9) && occupiedLeft(j, k - 1, i, cb) == false)
                        return true;
                }

                for (int k = j; k < 7; k++) //checkRightPath
                {
                    if ((cb[i][k+1] == -5 || cb[i][k+1] == -9) && occupiedRight(j, k + 1, i, cb) == false)
                        return true;
                }

                while (startRow > 0 && startCol < 7) //checkUpRightPath
                {
                    if ((cb[startRow-1][startCol+1] == -4 || cb[startRow-1][startCol+1] == -9) && occupiedUpRight(i, startRow - 1, j, startCol + 1, cb) == false)
                        return true;
                    startRow--;
                    startCol++;
                }

                startRow = i; startCol = j;
                while (startRow < 7 && startCol < 7) //checkDownRightPath
                {
                    if ((cb[startRow+1][startCol+1] == -4 || cb[startRow+1][startCol+1] == -9) && occupiedDownRight(i, startRow + 1, j, startCol + 1, cb) == false)
                        return true;
                    startRow++;
                    startCol++;
                }

                startRow = i; startCol = j;
                while (startRow > 0 && startCol > 0) //checkUpLeftPath
                {
                    if ((cb[startRow-1][startCol-1] == -4 || cb[startRow-1][startCol-1] == -9) && occupiedUpLeft(i, startRow - 1, j, startCol - 1, cb) == false)
                        return true;
                    startRow--;
                    startCol--;
                }

                startRow = i; startCol = j;
                while (startRow < 7 && startCol > 0) //checkDownLeftPath
                {
                    if ((cb[startRow+1][startCol-1] == -4 || cb[startRow+1][startCol-1] == -9) && occupiedDownLeft(i, startRow + 1, j, startCol - 1, cb) == false)
                        return true;
                    startRow++;
                    startCol--;
                }

                if (j == 0 && i != 0)
                {
                    if (cb[i-1][j+1] == -1) //checkPawn case left
                        return true;
                }

                if (j == 7 && i != 0)
                {
                    if (cb[i-1][j-1] == -1) //checkPawn case right
                        return true;
                }

                if (j != 0 && j != 7 && i != 0)
                {
                    if (cb[i-1][j+1] == -1 || cb[i-1][j-1] == -1) //checkPawn other cases
                        return true;
                }

                if (i == 0 && j == 0) //checkKing case angle up left
                {
                    if (cb[i + 1][j] == -2 || cb[i + 1][j + 1] == -2 || cb[i][j + 1] == -2)
                        return true;
                }

                if (i == 7 && j == 0) //checkKing case angle down left
                {
                    if (cb[i - 1][j] == -2 || cb[i - 1][j + 1] == -2 || cb[i][j + 1] == -2)
                        return true;
                }

                if (i == 0 && j == 7) //checkKing case angle up right
                {
                    if (cb[i][j - 1] == -2 || cb[i + 1][j - 1] == -2 || cb[i + 1][j] == -2)
                        return true;
                }

                if (i == 7 && j == 7) //checkKing case angle down right
                {
                    if (cb[i - 1][j] == -2 || cb[i - 1][j - 1] == -2 || cb[i][j - 1] == -2)
                        return true;
                }

                if (j == 0 && i != 0 && i != 7) //checkKing case left
                {
                    if (cb[i - 1][j] == -2 || cb[i + 1][j] == -2 || cb[i - 1][j + 1] == -2 || cb[i + 1][j + 1] == -2 || cb[i][j + 1] == -2)
                        return true;
                }

                if (j == 7 && i != 0 && i != 7) //checkKing case right
                {
                    if (cb[i - 1][j] == -2 || cb[i + 1][j] == -2 || cb[i - 1][j - 1] == -2 || cb[i + 1][j - 1] == -2 || cb[i][j - 1] == -2)
                        return true;
                }

                if (i == 0 && j != 0 && j != 7) //checkKing case up
                {
                    if (cb[i][j - 1] == -2 || cb[i][j + 1] == -2 || cb[i + 1][j - 1] == -2 || cb[i + 1][j + 1] == -2 || cb[i + 1][j] == -2)
                        return true;
                }

                if (i == 7 && j != 0 && j != 7) //checkKing case down
                {
                    if (cb[i][j - 1] == -2 || cb[i][j + 1] == -2 || cb[i - 1][j - 1] == -2 || cb[i - 1][j + 1] == -2 || cb[i - 1][j] == -2)
                        return true;
                }

                if (i != 0 && i != 7 && j != 0 && j != 7) //checkKing other cases
                {
                    if (cb[i - 1][j] == -2 || cb[i + 1][j] == -2 || cb[i][j - 1] == -2 || cb[i][j + 1] == -2 ||
                        cb[i - 1][j + 1] == -2 || cb[i - 1][j - 1] == -2 || cb[i + 1][j + 1] == -2 || cb[i + 1][j - 1] == -2)
                        return true;
                }

                //checkKnight

                if (i - 2 > -1 && j + 1 < 8)
                    if (cb[i - 2][j + 1] == -3)
                        return true;

                if (i - 1 > -1 && j + 2 < 8)
                    if (cb[i - 1][j + 2] == -3)
                        return true;

                if (i + 1 < 8 && j + 2 < 8)
                    if (cb[i + 1][j + 2] == -3)
                        return true;

                if (i + 2 < 8 && j + 1 < 8)
                    if (cb[i + 2][j + 1] == -3)
                        return true;

                if (i + 2 < 8 && j - 1 > -1)
                    if (cb[i + 2][j - 1] == -3)
                        return true;

                if (i + 1 < 8 && j - 2 > -1)
                    if (cb[i + 1][j - 2] == -3)
                        return true;

                if (i - 1 > -1 && j - 2 > -1)
                    if (cb[i - 1][j - 2] == -3)
                        return true;

                if (i - 2 > -1 && j - 1 > -1)
                    if (cb[i - 2][j - 1] == -3)
                        return true;

            }

        }

            
    }
    return false;
}


bool ChessBoard::underCheckWhite(int cb[8][8])
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {

            if (cb[i][j] == 2) //check white king 
            {
                int startRow = i;
                int startCol = j;

                for (int k = i; k < 7; k++) //checkDownPath
                {
                    if ((cb[k + 1][j] == -5 || cb[k + 1][j] == -9) && occupiedDown(i, k + 1, j, cb) == false)
                        return true;
                }

                for (int k = i; k > 0; k--) //checkUpPath
                {
                    if ((cb[k - 1][j] == -5 || cb[k - 1][j] == -9) && occupiedUp(i, k - 1, j, cb) == false)
                        return true;
                }

                for (int k = j; k > 0; k--) //checkLeftPath
                {
                    if ((cb[i][k - 1] == -5 || cb[i][k - 1] == -9) && occupiedLeft(j, k - 1, i, cb) == false)
                        return true;
                }

                for (int k = j; k < 7; k++) //checkRightPath
                {
                    if ((cb[i][k + 1] == -5 || cb[i][k + 1] == -9) && occupiedRight(j, k + 1, i, cb) == false)
                        return true;
                }

                while (startRow > 0 && startCol < 7) //checkUpRightPath
                {
                    if ((cb[startRow - 1][startCol + 1] == -4 || cb[startRow - 1][startCol + 1] == -9) && occupiedUpRight(i, startRow - 1, j, startCol + 1, cb) == false)
                        return true;
                    startRow--;
                    startCol++;
                }

                startRow = i; startCol = j;
                while (startRow < 7 && startCol < 7) //checkDownRightPath
                {
                    if ((cb[startRow + 1][startCol + 1] == -4 || cb[startRow + 1][startCol + 1] == -9) && occupiedDownRight(i, startRow + 1, j, startCol + 1, cb) == false)
                        return true;
                    startRow++;
                    startCol++;
                }

                startRow = i; startCol = j;
                while (startRow > 0 && startCol > 0) //checkUpLeftPath
                {
                    if ((cb[startRow - 1][startCol - 1] == -4 || cb[startRow - 1][startCol - 1] == -9) && occupiedUpLeft(i, startRow - 1, j, startCol - 1, cb) == false)
                        return true;
                    startRow--;
                    startCol--;
                }

                startRow = i; startCol = j;
                while (startRow < 7 && startCol > 0) //checkDownLeftPath
                {
                    if ((cb[startRow + 1][startCol - 1] == -4 || cb[startRow + 1][startCol - 1] == -9) && occupiedDownLeft(i, startRow + 1, j, startCol - 1, cb) == false)
                        return true;
                    startRow++;
                    startCol--;
                }

                if (j == 0 && i != 0)
                {
                    if (cb[i - 1][j + 1] == -1) //checkPawn case left
                        return true;
                }

                if (j == 7 && i != 0)
                {
                    if (cb[i - 1][j - 1] == -1) //checkPawn case right
                        return true;
                }

                if (j != 0 && j != 7 && i != 0)
                {
                    if (cb[i - 1][j + 1] == -1 || cb[i - 1][j - 1] == -1) //checkPawn other cases
                        return true;
                }

                if (i == 0 && j == 0) //checkKing case angle up left
                {
                    if (cb[i + 1][j] == -2 || cb[i + 1][j + 1] == -2 || cb[i][j + 1] == -2)
                        return true;
                }

                if (i == 7 && j == 0) //checkKing case angle down left
                {
                    if (cb[i - 1][j] == -2 || cb[i - 1][j + 1] == -2 || cb[i][j + 1] == -2)
                        return true;
                }

                if (i == 0 && j == 7) //checkKing case angle up right
                {
                    if (cb[i][j - 1] == -2 || cb[i + 1][j - 1] == -2 || cb[i + 1][j] == -2)
                        return true;
                }

                if (i == 7 && j == 7) //checkKing case angle down right
                {
                    if (cb[i - 1][j] == -2 || cb[i - 1][j - 1] == -2 || cb[i][j - 1] == -2)
                        return true;
                }

                if (j == 0 && i != 0 && i != 7) //checkKing case left
                {
                    if (cb[i - 1][j] == -2 || cb[i + 1][j] == -2 || cb[i - 1][j + 1] == -2 || cb[i + 1][j + 1] == -2 || cb[i][j + 1] == -2)
                        return true;
                }

                if (j == 7 && i != 0 && i != 7) //checkKing case right
                {
                    if (cb[i - 1][j] == -2 || cb[i + 1][j] == -2 || cb[i - 1][j - 1] == -2 || cb[i + 1][j - 1] == -2 || cb[i][j - 1] == -2)
                        return true;
                }

                if (i == 0 && j != 0 && j != 7) //checkKing case up
                {
                    if (cb[i][j - 1] == -2 || cb[i][j + 1] == -2 || cb[i + 1][j - 1] == -2 || cb[i + 1][j + 1] == -2 || cb[i + 1][j] == -2)
                        return true;
                }

                if (i == 7 && j != 0 && j != 7) //checkKing case down
                {
                    if (cb[i][j - 1] == -2 || cb[i][j + 1] == -2 || cb[i - 1][j - 1] == -2 || cb[i - 1][j + 1] == -2 || cb[i - 1][j] == -2)
                        return true;
                }

                if (i != 0 && i != 7 && j != 0 && j != 7) //checkKing other cases
                {
                    if (cb[i - 1][j] == -2 || cb[i + 1][j] == -2 || cb[i][j - 1] == -2 || cb[i][j + 1] == -2 ||
                        cb[i - 1][j + 1] == -2 || cb[i - 1][j - 1] == -2 || cb[i + 1][j + 1] == -2 || cb[i + 1][j - 1] == -2)
                        return true;
                }

                
                //checkKnight 

                if (i - 2 > -1 && j + 1 < 8)
                    if (cb[i - 2][j + 1] == -3)
                        return true;

                if (i - 1 > -1 && j + 2 < 8)
                    if (cb[i - 1][j + 2] == -3)
                        return true;

                if (i + 1 < 8 && j + 2 < 8)
                    if (cb[i + 1][j + 2] == -3)
                        return true;

                if (i + 2 < 8 && j + 1 < 8)
                    if (cb[i + 2][j + 1] == -3)
                        return true;

                if (i + 2 < 8 && j - 1 > -1)
                    if (cb[i + 2][j - 1] == -3)
                        return true;

                if (i + 1 < 8 && j - 2 > -1)
                    if (cb[i + 1][j - 2] == -3)
                        return true;

                if (i - 1 > -1 && j - 2 > -1)
                    if (cb[i - 1][j - 2] == -3)
                        return true;

                if (i - 2 > -1 && j - 1 > -1)
                    if (cb[i - 2][j - 1] == -3)
                        return true;


            }

        }


    }
    return false;
}


bool ChessBoard::underCheckBlack(int cb[8][8])
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (cb[i][j] == -2) //check black king 
            {
                int startRow = i;
                int startCol = j;

                for (int k = i; k < 7; k++) //checkDownPath
                {
                    if ((cb[k + 1][j] == 5 || cb[k + 1][j] == 9) && occupiedDown(i, k + 1, j, cb) == false)
                        return true;
                }

                for (int k = i; k > 0; k--) //checkUpPath
                {
                    if ((cb[k - 1][j] == 5 || cb[k - 1][j] == 9) && occupiedUp(i, k - 1, j, cb) == false)
                        return true;
                }

                for (int k = j; k > 0; k--) //checkLeftPath
                {
                    if ((cb[i][k - 1] == 5 || cb[i][k - 1] == 9) && occupiedLeft(j, k - 1, i, cb) == false)
                        return true;
                }

                for (int k = j; k < 7; k++) //checkRightPath
                {
                    if ((cb[i][k + 1] == 5 || cb[i][k + 1] == 9) && occupiedRight(j, k + 1, i, cb) == false)
                        return true;
                }

                while (startRow > 0 && startCol < 7) //checkUpRightPath
                {
                    if ((cb[startRow - 1][startCol + 1] == 4 || cb[startRow - 1][startCol + 1] == 9) && occupiedUpRight(i, startRow - 1, j, startCol + 1, cb) == false)
                        return true;
                    startRow--;
                    startCol++;
                }

                startRow = i; startCol = j;
                while (startRow < 7 && startCol < 7) //checkDownRightPath
                {
                    if ((cb[startRow + 1][startCol + 1] == 4 || cb[startRow + 1][startCol + 1] == 9) && occupiedDownRight(i, startRow + 1, j, startCol + 1, cb) == false)
                        return true;
                    startRow++;
                    startCol++;
                }

                startRow = i; startCol = j;
                while (startRow > 0 && startCol > 0) //checkUpLeftPath
                {
                    if ((cb[startRow - 1][startCol - 1] == 4 || cb[startRow - 1][startCol - 1] == 9) && occupiedUpLeft(i, startRow - 1, j, startCol - 1, cb) == false)
                        return true;
                    startRow--;
                    startCol--;
                }

                startRow = i; startCol = j;
                while (startRow < 7 && startCol > 0) //checkDownLeftPath
                {
                    if ((cb[startRow + 1][startCol - 1] == 4 || cb[startRow + 1][startCol - 1] == 9) && occupiedDownLeft(i, startRow + 1, j, startCol - 1, cb) == false)
                        return true;
                    startRow++;
                    startCol--;
                }

                if (j == 0 && i != 7)
                {
                    if (cb[i + 1][j + 1] == 1) //checkPawn case left
                        return true;
                }

                if (j == 7 && i != 7)
                {
                    if (cb[i + 1][j - 1] == 1) //checkPawn case right
                        return true;
                }

                if (j != 0 && j != 7 && i != 7)
                {
                    if (cb[i + 1][j + 1] == 1 || cb[i + 1][j - 1] == 1) //checkPawn other cases
                        return true;
                }

                if (i == 0 && j == 0) //checkKing case angle up left
                {
                    if (cb[i + 1][j] == 2 || cb[i + 1][j + 1] == 2 || cb[i][j + 1] == 2)
                        return true;
                }

                if (i == 7 && j == 0) //checkKing case angle down left
                {
                    if (cb[i - 1][j] == 2 || cb[i - 1][j + 1] == 2 || cb[i][j + 1] == 2)
                        return true;
                }

                if (i == 0 && j == 7) //checkKing case angle up right
                {
                    if (cb[i][j - 1] == 2 || cb[i + 1][j - 1] == 2 || cb[i + 1][j] == 2)
                        return true;
                }

                if (i == 7 && j == 7) //checkKing case angle down right
                {
                    if (cb[i - 1][j] == 2 || cb[i - 1][j - 1] == 2 || cb[i][j - 1] == 2)
                        return true;
                }

                if (j == 0 && i != 0 && i != 7) //checkKing case left
                {
                    if (cb[i - 1][j] == 2 || cb[i + 1][j] == 2 || cb[i - 1][j + 1] == 2 || cb[i + 1][j + 1] == 2 || cb[i][j + 1] == 2)
                        return true;
                }

                if (j == 7 && i != 0 && i != 7) //checkKing case right
                {
                    if (cb[i - 1][j] == 2 || cb[i + 1][j] == 2 || cb[i - 1][j - 1] == 2 || cb[i + 1][j - 1] == 2 || cb[i][j - 1] == 2)
                        return true;
                }

                if (i == 0 && j != 0 && j != 7) //checkKing case up
                {
                    if (cb[i][j - 1] == 2 || cb[i][j + 1] == 2 || cb[i + 1][j - 1] == 2 || cb[i + 1][j + 1] == 2 || cb[i + 1][j] == 2)
                        return true;
                }

                if (i == 7 && j != 0 && j != 7) //checkKing case down
                {
                    if (cb[i][j - 1] == 2 || cb[i][j + 1] == 2 || cb[i - 1][j - 1] == 2 || cb[i - 1][j + 1] == 2 || cb[i - 1][j] == 2)
                        return true;
                }

                if (i != 0 && i != 7 && j != 0 && j != 7) //checkKing other cases
                {
                    if (cb[i - 1][j] == 2 || cb[i + 1][j] == 2 || cb[i][j - 1] == 2 || cb[i][j + 1] == 2 ||
                        cb[i - 1][j + 1] == 2 || cb[i - 1][j - 1] == 2 || cb[i + 1][j + 1] == 2 || cb[i + 1][j - 1] == 2)
                        return true;
                }


                //checkKnight

                if (i - 2 > -1 && j + 1 < 8)
                    if (cb[i - 2][j + 1] == 3)
                        return true;

                if (i - 1 > -1 && j + 2 < 8)
                    if (cb[i - 1][j + 2] == 3)
                        return true;

                if (i + 1 < 8 && j + 2 < 8)
                    if (cb[i + 1][j + 2] == 3)
                        return true;

                if (i + 2 < 8 && j + 1 < 8)
                    if (cb[i + 2][j + 1] == 3)
                        return true;

                if (i + 2 < 8 && j - 1 > -1)
                    if (cb[i + 2][j - 1] == 3)
                        return true;

                if (i + 1 < 8 && j - 2 > -1)
                    if (cb[i + 1][j - 2] == 3)
                        return true;

                if (i - 1 > -1 && j - 2 > -1)
                    if (cb[i - 1][j - 2] == 3)
                        return true;

                if (i - 2 > -1 && j - 1 > -1)
                    if (cb[i - 2][j - 1] == 3)
                        return true;

            }
        }
    }
    return false;
}

