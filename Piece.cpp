#include "ChessBoard.h"
#include "Piece.h"
#include "Game.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"

#include <iostream>

extern int defaultBoardState[8][8];

Piece::Piece(QGraphicsItem *parent) : QGraphicsPixmapItem(parent)
{
    setAcceptDrops(true);
    
    moveSound = new QMediaPlayer();
    moveSound->setMedia(QUrl("qrc:/sounds/move.wav"));
    captureSound = new QMediaPlayer();
    captureSound->setMedia(QUrl("qrc:/sounds/capture.mp3"));
    promotionSound = new QMediaPlayer();
    promotionSound->setMedia(QUrl("qrc:/sounds/promotion.wav"));
    checkSound = new QMediaPlayer();
    checkSound->setMedia(QUrl("qrc:/sounds/check.wav"));
    endSound = new QMediaPlayer();
    endSound->setMedia(QUrl("qrc:/sounds/end.wav"));

}

void Piece::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
        
        Piece::setPrevPos(Piece::pos()); 
}

void Piece::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
     QPointF lastPoint = mapToScene(event->lastPos());
     Piece::setPos(lastPoint.x() - 40, lastPoint.y() - 40);
}

void Piece::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    Game* game = Game::getInstance();
    game->setTurn();

    QList<QGraphicsItem*> colliders = Piece::collidingItems();
    int prevRow, prevCol, nextRow, nextCol, targetRow, targetCol, value;

    
    if (colliders.length() > 0) 
    {
       
        foreach(QGraphicsItem *collider, colliders) 
        {
            QGraphicsPixmapItem *target = dynamic_cast<QGraphicsPixmapItem*>(collider);

            if (target && game->isThinking == false)
            {

                if ((this->name == "W_Pawn" && game->turn == "white") || (this->name == "B_Pawn" && game->turn == "black"))
                {
                    if (Pawn::pawnCapture(this, static_cast<Piece*>(target), defaultBoardState)) 
                    {
                        prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                        prevCol = ChessBoard::switchCol(this->getPrevPos().x());
                       
                        targetRow = ChessBoard::switchRow(target->pos().y());
                        targetCol = ChessBoard::switchCol(target->pos().x());
                        value = defaultBoardState[targetRow][targetCol];

                        this->setPos(target->pos());
                        this->leftStart = true;
                        this->setPrevPos(this->pos());

                        nextRow = ChessBoard::switchRow(this->pos().y());
                        nextCol = ChessBoard::switchCol(this->pos().x());

                        if (this->name == "W_Pawn")
                        {
                            defaultBoardState[nextRow][nextCol] = 1;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = 1;
                                return;
                            }

                            if (nextRow == 0)
                            {
                                this->setPieceName("W_Queen");
                                this->setPixmap(QPixmap(":/images/queen_w.svg").scaled(80, 80));
                                defaultBoardState[nextRow][nextCol] = 9;
                                promotionSound->play();
                            }
                        }

                        else
                        {
                            defaultBoardState[nextRow][nextCol] = -1;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = -1;
                                return;
                            }

                            if (nextRow == 7)
                            {
                                this->setPieceName("B_Queen");
                                this->setPixmap(QPixmap(":/images/queen_b.svg").scaled(80, 80));
                                defaultBoardState[nextRow][nextCol] = -9;
                                promotionSound->play();
                            }
                        }

                        this->getPieceScene()->removeItem(target);
                        target->setPos(-280, -280);

                        game->currentMove++;
                        if (ChessBoard::underCheck(defaultBoardState))
                            checkSound->play();
                        else
                            captureSound->play();

                        game->setTurn();
                        return;
                    }

                    else 
                    {
                        this->setPos(this->getPrevPos());
                        return;
                    }
                }

                if ((this->name == "W_Rook" && game->turn == "white") || (this->name == "B_Rook" && game->turn == "black"))
                {
                    if (Rook::rookCapture(this, static_cast<Piece*>(target), defaultBoardState))
                    {
                        prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                        prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                        targetRow = ChessBoard::switchRow(target->pos().y());
                        targetCol = ChessBoard::switchCol(target->pos().x());
                        value = defaultBoardState[targetRow][targetCol];

                        this->setPos(target->pos());
                        this->leftStart = true;
                        this->setPrevPos(this->pos());

                        nextRow = ChessBoard::switchRow(this->pos().y());
                        nextCol = ChessBoard::switchCol(this->pos().x());

                        if (this->name == "W_Rook")
                        {
                            defaultBoardState[nextRow][nextCol] = 5;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = 5;
                                return;
                            }

                        }

                        else
                        {
                            defaultBoardState[nextRow][nextCol] = -5;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = -5;
                                return;
                            }
                        }

                        this->getPieceScene()->removeItem(target);
                        target->setPos(-280, -280);

                        game->currentMove++;
                        if (ChessBoard::underCheck(defaultBoardState))
                            checkSound->play();
                        else
                            captureSound->play();

                        game->setTurn();
                        return;
                    }

                    else
                    {
                        this->setPos(this->getPrevPos());
                        return;
                    }
                }

                if ((this->name == "W_Knight" && game->turn == "white") || (this->name == "B_Knight" && game->turn == "black"))
                {
                    if (Knight::knightCapture(this, static_cast<Piece*>(target), defaultBoardState))
                    {
                        prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                        prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                        targetRow = ChessBoard::switchRow(target->pos().y());
                        targetCol = ChessBoard::switchCol(target->pos().x());
                        value = defaultBoardState[targetRow][targetCol];

                        this->setPos(target->pos());
                        this->leftStart = true;
                        this->setPrevPos(this->pos());

                        nextRow = ChessBoard::switchRow(this->pos().y());
                        nextCol = ChessBoard::switchCol(this->pos().x());

                        if (this->name == "W_Knight")
                        {
                            defaultBoardState[nextRow][nextCol] = 3;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = 3;
                                return;
                            }

                        }

                        else
                        {
                            defaultBoardState[nextRow][nextCol] = -3;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = -3;
                                return;
                            }

                        }

                        this->getPieceScene()->removeItem(target);
                        target->setPos(-280, -280);

                        game->currentMove++;
                        if (ChessBoard::underCheck(defaultBoardState))
                            checkSound->play();
                        else
                            captureSound->play();

                        game->setTurn();
                        return;
                    }

                    else
                    {
                        this->setPos(this->getPrevPos());
                        return;
                    }
                }

                if ((this->name == "W_Bishop" && game->turn == "white") || (this->name == "B_Bishop" && game->turn == "black"))
                {
                    if (Bishop::bishopCapture(this, static_cast<Piece*>(target), defaultBoardState))
                    {
                        prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                        prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                        targetRow = ChessBoard::switchRow(target->pos().y());
                        targetCol = ChessBoard::switchCol(target->pos().x());
                        value = defaultBoardState[targetRow][targetCol];

                        this->setPos(target->pos());
                        this->leftStart = true;   
                        this->setPrevPos(this->pos());

                        nextRow = ChessBoard::switchRow(this->pos().y());
                        nextCol = ChessBoard::switchCol(this->pos().x());

                        if (this->name == "W_Bishop")
                        {
                            defaultBoardState[nextRow][nextCol] = 4;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = 4;
                                return;
                            }

                        }

                        else
                        {
                            defaultBoardState[nextRow][nextCol] = -4;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = -4;
                                return;
                            }

                        }

                        this->getPieceScene()->removeItem(target);
                        target->setPos(-280, -280);

                        game->currentMove++;
                        if (ChessBoard::underCheck(defaultBoardState))
                            checkSound->play();
                        else
                            captureSound->play();

                        game->setTurn();
                        return;
                    }

                    else
                    {
                        this->setPos(this->getPrevPos());
                        return;
                    }
                }

                if ((this->name == "W_Queen" && game->turn == "white") || (this->name == "B_Queen" && game->turn == "black"))
                {
                    if (Queen::queenCapture(this, static_cast<Piece*>(target), defaultBoardState))
                    {
                        prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                        prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                        targetRow = ChessBoard::switchRow(target->pos().y());
                        targetCol = ChessBoard::switchCol(target->pos().x());
                        value = defaultBoardState[targetRow][targetCol];

                        this->setPos(target->pos());
                        this->leftStart = true;
                        this->setPrevPos(this->pos());

                        nextRow = ChessBoard::switchRow(this->pos().y());
                        nextCol = ChessBoard::switchCol(this->pos().x());

                        if (this->name == "W_Queen")
                        {
                            defaultBoardState[nextRow][nextCol] = 9;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = 9;
                                return;
                            }

                        }

                        else
                        {
                            defaultBoardState[nextRow][nextCol] = -9;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = -9;
                                return;
                            }

                        }

                        this->getPieceScene()->removeItem(target);
                        target->setPos(-280, -280);

                        game->currentMove++;
                        if (ChessBoard::underCheck(defaultBoardState))
                            checkSound->play();
                        else
                            captureSound->play();

                        game->setTurn();
                        return;
                    }

                    else
                    {
                        this->setPos(this->getPrevPos());
                        return;
                    }
                }

                if ((this->name == "W_King" && game->turn == "white") || (this->name == "B_King" && game->turn == "black"))
                {
                    if (King::kingCapture(this, static_cast<Piece*>(target)))
                    {
                        prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                        prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                        targetRow = ChessBoard::switchRow(target->pos().y());
                        targetCol = ChessBoard::switchCol(target->pos().x());
                        value = defaultBoardState[targetRow][targetCol];

                        this->setPos(target->pos());
                        this->leftStart = true;
                        this->setPrevPos(this->pos());

                        nextRow = ChessBoard::switchRow(this->pos().y());
                        nextCol = ChessBoard::switchCol(this->pos().x());

                        if (this->name == "W_King")
                        {
                            defaultBoardState[nextRow][nextCol] = 2;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = 2;
                                return;
                            }
                        }

                        else
                        {
                            defaultBoardState[nextRow][nextCol] = -2;
                            defaultBoardState[prevRow][prevCol] = 0;

                            if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                            {
                                this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                                this->setPrevPos(this->pos());
                                defaultBoardState[nextRow][nextCol] = value;
                                defaultBoardState[prevRow][prevCol] = -2;
                                return;
                            }
                        }

                        this->getPieceScene()->removeItem(target);
                        target->setPos(-280, -280);

                        game->currentMove++;
                        if (ChessBoard::underCheck(defaultBoardState))
                            checkSound->play();
                        else
                            captureSound->play();

                        game->setTurn();
                        return;
                    }
                    else
                    {
                        this->setPos(this->getPrevPos());
                        return;
                    }
                }
         
            }
        }

        if (colliders.length() == 1 && game->isThinking == false)
        {
            if ((this->name == "W_Pawn" && game->turn=="white") || (this->name == "B_Pawn" && game->turn=="black"))
            {

                if (Pawn::pawnMove(this, colliders[0], defaultBoardState))
                {

                    prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                    prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                    this->setPos(colliders[0]->pos());
                    this->prevPos = this->pos();


                    nextRow = ChessBoard::switchRow(this->pos().y());
                    nextCol = ChessBoard::switchCol(this->pos().x());


                    if (this->name == "W_Pawn")
                    {
                        defaultBoardState[nextRow][nextCol] = 1;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = 1;

                            return;
                        }

                        if (nextRow == 0)
                        {
                            this->setPieceName("W_Queen");
                            this->setPixmap(QPixmap(":/images/queen_w.svg").scaled(80, 80));
                            defaultBoardState[nextRow][nextCol] = 9;
                            promotionSound->play();
                        }


                    }

                    else
                    {
                        defaultBoardState[nextRow][nextCol] = -1;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = -1;

                            return;
                        }

                        if (nextRow == 7)
                        {
                            this->setPieceName("B_Queen");
                            this->setPixmap(QPixmap(":/images/queen_b.svg").scaled(80, 80));
                            defaultBoardState[nextRow][nextCol] = -9;
                            promotionSound->play();
                        }
                      
                    }

                    if (!leftStart)
                    {
                        leftStart = true;
                    }

                    game->currentMove++;
                    if (ChessBoard::underCheck(defaultBoardState))
                        checkSound->play();
                    else
                        moveSound->play();

                    game->setTurn();
                    return;

                }
                

                else
                {
                    this->setPos(prevPos);
                    return;
                }

                
            }
            
            else if ((this->name == "W_Rook" && game->turn == "white") || (this->name == "B_Rook" && game->turn == "black"))
            {
                
                if (Rook::rookMove(this, colliders, defaultBoardState))
                {
                    
                    prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                    prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                    this->setPos(colliders[0]->pos());
                    this->prevPos = this->pos();


                    nextRow = ChessBoard::switchRow(this->pos().y());
                    nextCol = ChessBoard::switchCol(this->pos().x());

                    if (this->name == "W_Rook")
                    {
                        defaultBoardState[nextRow][nextCol] = 5;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = 5;

                            return;
                        }

                    }

                    else
                    {
                        defaultBoardState[nextRow][nextCol] = -5;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = -5;

                            return;
                        }
                    }

                    

                    if (!leftStart)
                    {
                        leftStart = true;
                    }

                    game->currentMove++;
                    if (ChessBoard::underCheck(defaultBoardState))
                        checkSound->play();
                    else
                        moveSound->play();

                    game->setTurn();
                    return;
                    
                }

                else 
                {
                    this->setPos(prevPos);
                    return;
                }

                
            }

            else if ((this->name == "W_Bishop" && game->turn == "white") || (this->name == "B_Bishop" && game->turn == "black"))
            {

                if (Bishop::bishopMove(this, colliders,defaultBoardState))
                {
                    prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                    prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                    this->setPos(colliders[0]->pos());
                    this->prevPos = this->pos();


                    nextRow = ChessBoard::switchRow(this->pos().y());
                    nextCol = ChessBoard::switchCol(this->pos().x());

                    if (this->name == "W_Bishop")
                    {
                        defaultBoardState[nextRow][nextCol] = 4;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = 4;

                            return;
                        }
                    }

                    else
                    {
                        defaultBoardState[nextRow][nextCol] = -4;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = -4;

                            return;
                        }
                    }

                    if (!leftStart) 
                    {
                        leftStart = true;
                    }

                    game->currentMove++;
                    if (ChessBoard::underCheck(defaultBoardState))
                        checkSound->play();
                    else
                        moveSound->play();

                    game->setTurn();
                    return;

                }

                else 
                {
                    this->setPos(prevPos);
                    return;
                }

               
            }

            else if ((this->name == "W_Knight" && game->turn == "white") || (this->name == "B_Knight" && game->turn == "black"))
            {
                if (Knight::knightMove(this, colliders, defaultBoardState))
                {
                    prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                    prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                    this->setPos(colliders[0]->pos());
                    this->prevPos = this->pos();


                    nextRow = ChessBoard::switchRow(this->pos().y());
                    nextCol = ChessBoard::switchCol(this->pos().x());

                    if (this->name == "W_Knight")
                    {
                        defaultBoardState[nextRow][nextCol] = 3;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = 3;

                            return;
                        }
                    }

                    else
                    {
                        defaultBoardState[nextRow][nextCol] = -3;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = -3;

                            return;
                        }
                    }

                    if (!leftStart) 
                    {
                        leftStart = true;
                    }

                    game->currentMove++;
                    if (ChessBoard::underCheck(defaultBoardState))
                        checkSound->play();
                    else
                        moveSound->play();

                    game->setTurn();
                    return;

                }

                else 
                {
                    this->setPos(prevPos);
                    return;
                }

            }

            else if ((this->name == "W_Queen" && game->turn == "white") || (this->name == "B_Queen" && game->turn == "black"))
            {

                if (Queen::queenMove(this, colliders, defaultBoardState))
                {
                    prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                    prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                    this->setPos(colliders[0]->pos());
                    this->prevPos = this->pos();


                    nextRow = ChessBoard::switchRow(this->pos().y());
                    nextCol = ChessBoard::switchCol(this->pos().x());

                    if (this->name == "W_Queen")
                    {
                        defaultBoardState[nextRow][nextCol] = 9;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = 9;

                            return;
                        }
                    }

                    else
                    {
                        defaultBoardState[nextRow][nextCol] = -9;
                        defaultBoardState[prevRow][prevCol] = 0;

                        if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            this->prevPos = this->pos();
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = -9;

                            return;
                        }

                    }


                    if (!leftStart)
                    {
                        leftStart = true;
                    }

                    game->currentMove++;
                    if (ChessBoard::underCheck(defaultBoardState))
                        checkSound->play();
                    else
                        moveSound->play();

                    game->setTurn();
                    return;

                }

                else
                {
                    this->setPos(prevPos);
                    return;
                }
            }

            else if ((this->name == "W_King" && game->turn == "white") || (this->name == "B_King" && game->turn == "black"))
            {

                if (King::kingMove(this, colliders)) 
                {
                    prevRow = ChessBoard::switchRow(this->getPrevPos().y());
                    prevCol = ChessBoard::switchCol(this->getPrevPos().x());

                    this->setPos(colliders[0]->pos());
                    this->prevPos = this->pos();


                    nextRow = ChessBoard::switchRow(this->pos().y());
                    nextCol = ChessBoard::switchCol(this->pos().x());

                    if (this->name == "W_King")
                    {              
                        defaultBoardState[nextRow][nextCol] = 2;
                        defaultBoardState[prevRow][prevCol] = 0;
                        if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = 2;
                            return;
                        }
                    }

                    else
                    {
                        defaultBoardState[nextRow][nextCol] = -2;
                        defaultBoardState[prevRow][prevCol] = 0;
                        if (ChessBoard::underCheckBlack(defaultBoardState) == true)
                        {
                            this->setPos(ChessBoard::switchX(prevCol), ChessBoard::switchX(prevRow));
                            defaultBoardState[nextRow][nextCol] = 0;
                            defaultBoardState[prevRow][prevCol] = -2;
                            return;
                        }
                    }

                /*std::cout << defaultBoardState[0][0] << " " << defaultBoardState[0][1] << " " << defaultBoardState[0][2] << " " << defaultBoardState[0][3] << " " << defaultBoardState[0][4] << " " << defaultBoardState[0][5] << " " << defaultBoardState[0][6] << " " << defaultBoardState[0][7] << " " << "\n"
                            << defaultBoardState[1][0] << " " << defaultBoardState[1][1] << " " << defaultBoardState[1][2] << " " << defaultBoardState[1][3] << " " << defaultBoardState[1][4] << " " << defaultBoardState[1][5] << " " << defaultBoardState[1][6] << " " << defaultBoardState[1][7] << " " << "\n"
                            << defaultBoardState[2][0] << " " << defaultBoardState[2][1] << " " << defaultBoardState[2][2] << " " << defaultBoardState[2][3] << " " << defaultBoardState[2][4] << " " << defaultBoardState[2][5] << " " << defaultBoardState[2][6] << " " << defaultBoardState[2][7] << " " << "\n"
                            << defaultBoardState[3][0] << " " << defaultBoardState[3][1] << " " << defaultBoardState[3][2] << " " << defaultBoardState[3][3] << " " << defaultBoardState[3][4] << " " << defaultBoardState[3][5] << " " << defaultBoardState[3][6] << " " << defaultBoardState[3][7] << " " << "\n"
                            << defaultBoardState[4][0] << " " << defaultBoardState[4][1] << " " << defaultBoardState[4][2] << " " << defaultBoardState[4][3] << " " << defaultBoardState[4][4] << " " << defaultBoardState[4][5] << " " << defaultBoardState[4][6] << " " << defaultBoardState[4][7] << " " << "\n"
                            << defaultBoardState[5][0] << " " << defaultBoardState[5][1] << " " << defaultBoardState[5][2] << " " << defaultBoardState[5][3] << " " << defaultBoardState[5][4] << " " << defaultBoardState[5][5] << " " << defaultBoardState[5][6] << " " << defaultBoardState[5][7] << " " << "\n"
                            << defaultBoardState[6][0] << " " << defaultBoardState[6][1] << " " << defaultBoardState[6][2] << " " << defaultBoardState[6][3] << " " << defaultBoardState[6][4] << " " << defaultBoardState[6][5] << " " << defaultBoardState[6][6] << " " << defaultBoardState[6][7] << " " << "\n"
                            << defaultBoardState[7][0] << " " << defaultBoardState[7][1] << " " << defaultBoardState[7][2] << " " << defaultBoardState[7][3] << " " << defaultBoardState[7][4] << " " << defaultBoardState[7][5] << " " << defaultBoardState[7][6] << " " << defaultBoardState[7][7] << " " << "\n\n";*/

                    

                    if (!leftStart) 
                    {
                        leftStart = true;
                    }

                    game->currentMove++;
                    if (ChessBoard::underCheck(defaultBoardState))
                        checkSound->play();
                    else
                        moveSound->play();

                    game->setTurn();
                    return;
                }
                else 
                {
                    this->setPos(prevPos);
                    return;
                }

            }

            else
            {
                this->setPos(this->prevPos);
            }
            

        }

        else 
        {
            this->setPos(this->prevPos);
        }
    }

    
    else
    {
        this->setPos(this->prevPos);
    }
}
