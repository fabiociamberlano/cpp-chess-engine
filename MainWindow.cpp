#include "MainWindow.h"
#include "Button.h"
#include "Game.h"
#include <QWidget>
#include <QTime>
#include <QTimer>
#include <QMessageBox>
#include <iostream>

extern int defaultBoardState[8][8];

MainWindow::MainWindow(QWidget* parent) : session("Unicas", "ChessAI")
{
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFixedSize(1024, 768);

    scene.setSceneRect(0, 100, 1024, 768);
    setScene(&scene);
    
    hlay = new QHBoxLayout();
    line = new QLineEdit;
    
    list = session.getList();
    
    std::sort(list.begin(), list.end(), [](const QString& lhs, const QString& rhs)
        {
            int num_lhs = lhs.split(' ').last().toInt();
            int num_rhs = rhs.split(' ').last().toInt();
            return num_lhs < num_rhs;
        });

    newgameSound = new QMediaPlayer();
    newgameSound->setMedia(QUrl("qrc:/sounds/newgame.wav"));
}

void MainWindow::mainMenu()
{
    scene.clear();

    QGraphicsTextItem* titleText = new QGraphicsTextItem(QString("CHESS  AI"));
    QFont titleFont("comic sans", 50);
    titleText->setFont(titleFont);
    int txPos = this->width() / 2 - titleText->boundingRect().width() / 2;
    int tyPos = 150;
    titleText->setPos(txPos, tyPos);
    scene.addItem(titleText);


    Button* playButton = new Button(QString("Nuova Partita"));
    int pxPos = this->width() / 2 - playButton->boundingRect().width() / 2;
    int pyPos = 275;
    playButton->setPos(pxPos, pyPos);
    connect(playButton, SIGNAL(clicked()), this, SLOT(chooseElo()));
    scene.addItem(playButton);

    Button* loadButton = new Button(QString("Continua Partita"));
    int lxPos = this->width() / 2 - loadButton->boundingRect().width() / 2;
    int lyPos = 450;
    loadButton->setPos(lxPos, lyPos);
    connect(loadButton, SIGNAL(clicked()), this, SLOT(load()));
    scene.addItem(loadButton);

    Button* rankButton = new Button(QString("Classifica"));
    int rxPos = this->width() / 2 - rankButton->boundingRect().width() / 2;
    int ryPos = 625;
    rankButton->setPos(rxPos, ryPos);
    connect(rankButton, SIGNAL(clicked()), this, SLOT(rank()));
    scene.addItem(rankButton);
}

void MainWindow::chooseElo()
{
    line->setVisible(false);
    scene.clear();

    QGraphicsTextItem* titleText = new QGraphicsTextItem(QString("Scegli la difficolta'"));
    QFont titleFont("comic sans", 50);

    titleText->setFont(titleFont);
    int txPos = this->width() / 2 - titleText->boundingRect().width() / 2;
    int tyPos = 150;
    titleText->setPos(txPos, tyPos);
    scene.addItem(titleText);

    Button* beginnerButton = new Button(QString("Principiante (1000 Elo)"));
    int pxPos = this->width() / 2 - beginnerButton->boundingRect().width() / 2;
    int pyPos = 275;
    beginnerButton->setPos(pxPos, pyPos);
    connect(beginnerButton, SIGNAL(clicked()), this, SLOT(start1()));
    scene.addItem(beginnerButton);


    Button* interButton = new Button(QString("Intermedio (1500 Elo)"));
    int ixPos = this->width() / 2 - interButton->boundingRect().width() / 2;
    int iyPos = 450;
    interButton->setPos(ixPos, iyPos);
    connect(interButton, SIGNAL(clicked()), this, SLOT(start2()));
    scene.addItem(interButton);

    Button* masterButton = new Button(QString("Maestro (2000 Elo)"));
    int mxPos = this->width() / 2 - masterButton->boundingRect().width() / 2;
    int myPos = 625;
    masterButton->setPos(mxPos, myPos);
    connect(masterButton, SIGNAL(clicked()), this, SLOT(start3()));
    scene.addItem(masterButton);

    backButton* backMenuButton = new backButton(QString("Indietro"));
    int bxPos = 40;
    int byPos = 175;
    backMenuButton->setPos(bxPos, byPos);
    connect(backMenuButton, SIGNAL(clicked()), this, SLOT(mainMenu()));
    scene.addItem(backMenuButton);

}

void MainWindow::start1()
{
    Game* game = Game::getInstance();
    game->difficulty = 3;
    typeName();
}

void MainWindow::start2()
{
    Game* game = Game::getInstance();
    game->difficulty = 5;
    typeName();
}

void MainWindow::start3()
{
    Game* game = Game::getInstance();
    game->difficulty = 7;
    typeName();
}

void MainWindow::typeName()
{
    scene.clear();

    QGraphicsTextItem* titleText = new QGraphicsTextItem(QString("Inserisci il nome"));
    QFont titleFont("comic sans", 50);
    titleText->setFont(titleFont);
    int txPos = this->width() / 2 - titleText->boundingRect().width() / 2;
    int tyPos = 350;
    titleText->setPos(txPos, tyPos);
    scene.addItem(titleText);

    hlay->addWidget(line);
    hlay->setMargin(300);
    line->setFixedHeight(50);
    line->setFont(QFont("comic sans", 19));
    line->setMaxLength(20);
    line->setAlignment(Qt::AlignCenter);

    setLayout(hlay);
    line->setVisible(true);

    Button* startButton = new Button(QString("Inizia"));
    int sxPos = this->width() / 2 - startButton->boundingRect().width() / 2;
    int syPos = 600;
    startButton->setPos(sxPos, syPos);
    connect(startButton, SIGNAL(clicked()), this, SLOT(start()));
    scene.addItem(startButton);

    backButton* backEloButton = new backButton(QString("Indietro"));
    int bxPos = 40;
    int byPos = 175;
    backEloButton->setPos(bxPos, byPos);
    connect(backEloButton, SIGNAL(clicked()), this, SLOT(chooseElo()));
    scene.addItem(backEloButton);


}

void MainWindow::rank()
{
    scene.clear();

    QGraphicsTextItem* titleText = new QGraphicsTextItem(QString("Classifica"));
    QFont titleFont("comic sans", 50);
    titleText->setFont(titleFont);
    int txPos = this->width() / 2 - titleText->boundingRect().width() / 2;
    int tyPos = 150;
    titleText->setPos(txPos, tyPos);
    scene.addItem(titleText);

    int i = 0;
    int c = 0;

    while(i < list.length())
    {
        QGraphicsTextItem* rankList = new QGraphicsTextItem(list[i]);
        QFont titleFont2("comic sans", 25);
        rankList->setFont(titleFont2);
        int rlxPos = 400;
        int rlyPos = 250 + c;
        rankList->setPos(rlxPos, rlyPos);
        scene.addItem(rankList);
        i++;
        c += 50;
    }


    backButton* backMenuButton = new backButton(QString("Indietro"));
    int bxPos = 200;
    int byPos = 175;
    backMenuButton->setPos(bxPos, byPos);
    connect(backMenuButton, SIGNAL(clicked()), this, SLOT(mainMenu()));
    scene.addItem(backMenuButton);

    backButton* resetButton = new backButton(QString("Resetta"));
    int rxPos = 720;
    int ryPos = 175;
    resetButton->setPos(rxPos, ryPos);
    connect(resetButton, SIGNAL(clicked()), this, SLOT(resetRank()));
    connect(resetButton, SIGNAL(clicked()), this, SLOT(rank()));
    scene.addItem(resetButton);

}

void MainWindow::resetRank()
{
    list.clear();
    session.list.clear();
}

void MainWindow::start()
{
    
    line->setVisible(false);
    if (line->text() != nullptr)
        name = line->text();
    
    scene.clear();    
   
    scene.setSceneRect(-400, -250, 1024, 768);

    for (auto*& piece : pieces)
        piece = new Piece;

    ChessBoard::setBoard(scene, pieces);
    newgameSound->play();

    DigitalClock* timer = DigitalClock::getInstance();
    scene.addWidget(timer);
    timer->move(47,450);

    Game* game = Game::getInstance();
    connect(game, SIGNAL(aiMoved(int,int,int,int)), this, SLOT(aiMove(int,int,int,int)));
    connect(game, SIGNAL(gameEnded(int)), this, SLOT(gameEnded(int)));
    
}

void MainWindow::load()
{
    scene.clear();

    scene.setSceneRect(-400, -250, 1024, 768);

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            defaultBoardState[i][j] = session.boardState[i][j];
        }
    }

    for (auto*& piece : pieces)
        piece = new Piece;

    ChessBoard::loadBoard(scene, pieces, session.boardState);
    newgameSound->play();

    name = session.name;
    Game* game = Game::getInstance();
    game->currentMove = session.currentMove;
    game->difficulty = session.difficulty;
    game->setTurn();
    connect(game, SIGNAL(aiMoved(int, int, int, int)), this, SLOT(aiMove(int, int, int, int)));
    connect(game, SIGNAL(gameEnded(int)), this, SLOT(gameEnded(int)));

    DigitalClock* timer = DigitalClock::getInstance();
    scene.addWidget(timer);
    timer->move(47, 450);
    timer->counter = session.counter;

}

void MainWindow::aiMove(int startRow, int startCol, int destRow, int destCol)
{
    Piece* piece = new Piece();


    for (int i = 16; i < 32; i++)
    {

        if (pieces[i]->pos() == QPointF(ChessBoard::switchX(startCol), ChessBoard::switchX(startRow)))
        {
            pieces[i]->setPos(ChessBoard::switchX(destCol), ChessBoard::switchX(destRow));
            pieces[i]->setPrevPos(pieces[i]->pos());

            if (pieces[i]->getPieceName() == "B_Pawn" && destRow == 7)
            {
                pieces[i]->setPieceName("B_Queen");
                pieces[i]->setPixmap(QPixmap(":/images/queen_b.svg").scaled(80, 80));
                defaultBoardState[destRow][destCol] = -9;
                piece->promotionSound->play();
            }

            for (int j = 0; j < 16; j++)
            {

                if (pieces[j]->pos() == QPointF(ChessBoard::switchX(destCol), ChessBoard::switchX(destRow)))
                {
                    scene.removeItem(pieces[j]);
                    pieces[j]->setPos(-280, -280);

                    if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                        piece->checkSound->play();
                    else
                        piece->captureSound->play();
                    goto stop;
                }

            }

            if (ChessBoard::underCheckWhite(defaultBoardState) == true)
                piece->checkSound->play();
            else
               piece->moveSound->play();
            goto stop;
        }
    }

    stop:
    return;
}

void MainWindow::gameEnded(int winner)
{
    Piece* piece = new Piece();
    if (winner == 1)
    {
        DigitalClock* timer = DigitalClock::getInstance();
        QString s = QString::number(timer->counter);
     
        session.setList(name + " " + s);
        
        piece->endSound->play();
        QMessageBox::information(this, "Game Over", "You Won!");      
    }
    if (winner == 2)
    {
        piece->endSound->play();
        QMessageBox::information(this, "Game Over", "AI Won!");
    }
    if (winner == 0)
    {
        piece->endSound->play();
        QMessageBox::information(this, "Game Over", "Draw!");
    }
}

MainWindow::~MainWindow()
{
    
    DigitalClock* timer = DigitalClock::getInstance();

    session.setName(name);
  
    Game* game = Game::getInstance();

    session.setCurrentMove(game->currentMove);

    session.setCounter(timer->counter);

    session.setBoardState(defaultBoardState);

    session.setDifficulty(game->difficulty);

}

DigitalClock::DigitalClock(QWidget* parent) 
    : QLCDNumber(parent)
{
    setSegmentStyle(Filled);

    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &DigitalClock::showTime);
    timer->start(1000);

    showTime();
  
    resize(150, 60);
    
}

void DigitalClock::showTime()
{
    display(counter);
    counter++;
 
}

DigitalClock* DigitalClock::instance = 0;
DigitalClock* DigitalClock::getInstance()
{
    if (instance == 0)
    {
        instance = new DigitalClock();
    }

    return instance;
}
