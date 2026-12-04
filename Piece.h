#pragma once

#include <QGraphicsView>
#include <QGraphicsRectItem>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QGraphicsObject>
#include <QGraphicsSceneDragDropEvent>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QDebug>
#include <QMediaPlayer>




class Piece : public QGraphicsPixmapItem
{
public:
    Piece(QGraphicsItem *parent = nullptr);

    void setPieceScene(QGraphicsScene *graphicsScene) { pieceScene = graphicsScene; }
    QGraphicsScene *getPieceScene() { return pieceScene; }
    void setPieceName(QString pieceName) { name = pieceName; }
    QString getPieceName() { return name; }
    void setPrevPos(QPointF pos) { prevPos = pos; }
    QPointF getPrevPos() { return prevPos; }

    bool leftStart = false; 
    QMediaPlayer* moveSound;
    QMediaPlayer* captureSound;
    QMediaPlayer* promotionSound;
    QMediaPlayer* checkSound;
    QMediaPlayer* endSound;
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event);
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event);
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event);
private:
    QString name;
    QGraphicsScene *pieceScene;
    QPointF prevPos;   

 };