#include <QGraphicsRectItem>
#include <QGraphicsSceneMouseEvent>

class Button : public QObject, public QGraphicsRectItem 
{
    Q_OBJECT
public:

    Button(QString name, QGraphicsItem* parent = nullptr);

    void mousePressEvent(QGraphicsSceneMouseEvent* event);
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event);
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event);
signals:
    void clicked();
private:
    QGraphicsTextItem* text;
};

class backButton : public QObject, public QGraphicsRectItem
{
    Q_OBJECT
public:

    backButton(QString name, QGraphicsItem* parent = nullptr);
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event);
signals:
    void clicked();
private:
    QGraphicsTextItem* text;
};
