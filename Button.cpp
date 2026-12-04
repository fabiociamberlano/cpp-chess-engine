#include "Button.h"
#include <QGraphicsTextItem>
#include <QBrush>
#include <QFont>

Button::Button(QString name, QGraphicsItem* parent) : QGraphicsRectItem(parent) 
{
    setRect(0, 0, 600, 125);
    QBrush brush;
    brush.setStyle(Qt::SolidPattern);
    brush.setColor(QColor(118, 150, 86));
    setBrush(brush);
    
    text = new QGraphicsTextItem(name, this);
    QFont titleFont("comic sans", 19);
    text->setFont(titleFont);
    int xPos = rect().width() / 2 - text->boundingRect().width() / 2;
    int yPos = rect().height() / 2 - text->boundingRect().height() / 2;
    text->setPos(xPos, yPos);

    setAcceptHoverEvents(true);
}

void Button::mousePressEvent(QGraphicsSceneMouseEvent* event) 
{
    emit clicked();
}

void Button::hoverEnterEvent(QGraphicsSceneHoverEvent* event) 
{
    QBrush brush;
    brush.setStyle(Qt::SolidPattern);
    brush.setColor(QColor(118, 210, 86));
    setBrush(brush);
}

void Button::hoverLeaveEvent(QGraphicsSceneHoverEvent* event) 
{
    QBrush brush;
    brush.setStyle(Qt::SolidPattern);
    brush.setColor(QColor(118, 150, 86));
    setBrush(brush);
}

backButton::backButton(QString name, QGraphicsItem* parent) : QGraphicsRectItem(parent)
{
    setRect(0, 0, 100, 40);

    text = new QGraphicsTextItem(name, this);
    QFont titleFont("comic sans", 16);
    text->setFont(titleFont);
    int xPos = rect().width() / 2 - text->boundingRect().width() / 2;
    int yPos = rect().height() / 2 - text->boundingRect().height() / 2;
    text->setPos(xPos, yPos);

}

void backButton::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    emit clicked();
}
