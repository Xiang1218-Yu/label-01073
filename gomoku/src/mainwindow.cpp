#include "mainwindow.h"
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QApplication>

namespace Gomoku {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_board(new GameBoard(this))
    , m_controlPanel(new ControlPanel(this))
    , m_controller(new GameController(this))
{
    setupUI();
    setupConnections();
    setupMenuBar();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // 设置窗口属性
    setWindowTitle("五子棋 - Gomoku");
    setFixedSize(1000, 720);
    
    // 设置窗口背景
    setStyleSheet(R"(
        QMainWindow {
            background-color: #ecf0f1;
        }
    )");
    
    // 创建中央部件
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // 主布局
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    
    // 棋盘容器（带阴影效果）
    QWidget* boardContainer = new QWidget();
    boardContainer->setObjectName("boardContainer");
    boardContainer->setStyleSheet(R"(
        #boardContainer {
            background-color: #DEB887;
            border-radius: 12px;
            padding: 8px;
        }
    )");
    
    QVBoxLayout* boardLayout = new QVBoxLayout(boardContainer);
    boardLayout->setContentsMargins(8, 8, 8, 8);
    boardLayout->addWidget(m_board);
    
    // 控制面板容器
    QWidget* panelContainer = new QWidget();
    panelContainer->setObjectName("panelContainer");
    panelContainer->setFixedWidth(300);
    panelContainer->setStyleSheet(R"(
        #panelContainer {
            background-color: #f8f9fa;
            border-radius: 12px;
            border: 1px solid #dee2e6;
        }
    )");
    
    QVBoxLayout* panelLayout = new QVBoxLayout(panelContainer);
    panelLayout->setContentsMargins(0, 0, 0, 0);
    panelLayout->addWidget(m_controlPanel);
    
    mainLayout->addWidget(boardContainer);
    mainLayout->addWidget(panelContainer);
}

void MainWindow::setupConnections()
{
    // 控制面板信号
    connect(m_controlPanel, &ControlPanel::startGameClicked, 
            this, &MainWindow::onStartGame);
    connect(m_controlPanel, &ControlPanel::undoClicked, 
            this, &MainWindow::onUndoMove);
    connect(m_controlPanel, &ControlPanel::redoClicked, 
            this, &MainWindow::onRedoMove);
    connect(m_controlPanel, &ControlPanel::restartClicked, 
            this, &MainWindow::onRestartGame);
    connect(m_controlPanel, &ControlPanel::saveGameClicked, 
            this, &MainWindow::onSaveGame);
    connect(m_controlPanel, &ControlPanel::loadGameClicked, 
            this, &MainWindow::onLoadGame);
    connect(m_controlPanel, &ControlPanel::showStatsClicked, 
            this, &MainWindow::onShowStats);
    
    // 游戏控制器信号
    connect(m_controller, &GameController::boardUpdated, 
            this, &MainWindow::onBoardUpdated);
    connect(m_controller, &GameController::gameOver, 
            this, &MainWindow::onGameOver);
    connect(m_controller, &GameController::currentPlayerChanged, 
            this, &MainWindow::onCurrentPlayerChanged);
    
    // 棋盘点击信号
    connect(m_board, &GameBoard::cellClicked, 
            this, &MainWindow::onCellClicked);
}

void MainWindow::setupMenuBar()
{
    QMenuBar* menuBar = this->menuBar();
    
    // 游戏菜单
    QMenu* gameMenu = menuBar->addMenu("游戏(&G)");
    
    QAction* newGameAction = gameMenu->addAction("新游戏(&N)");
    newGameAction->setShortcut(QKeySequence::New);
    connect(newGameAction, &QAction::triggered, this, &MainWindow::onStartGame);
    
    QAction* undoAction = gameMenu->addAction("悔棋(&U)");
    undoAction->setShortcut(QKeySequence::Undo);
    connect(undoAction, &QAction::triggered, this, &MainWindow::onUndoMove);
    
    gameMenu->addSeparator();
    
    QAction* exitAction = gameMenu->addAction("退出(&X)");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, qApp, &QApplication::quit);
    
    // 帮助菜单
    QMenu* helpMenu = menuBar->addMenu("帮助(&H)");
    
    QAction* aboutAction = helpMenu->addAction("关于(&A)");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("关于五子棋");
        msgBox.setText("<h3>五子棋 v1.0</h3>"
            "<p>基于 Qt 6 开发的跨平台五子棋游戏</p>"
            "<p>支持人人对战和人机对战模式</p>"
            "<p>© 2024 Gomoku Game</p>");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.addButton("确定", QMessageBox::AcceptRole);
        msgBox.exec();
    });
}

void MainWindow::onStartGame()
{
    GameMode mode = m_controlPanel->getSelectedMode();
    m_controller->startGame(mode);
    m_board->setInteractive(true);
    m_controlPanel->setGameStarted(true);
    m_controlPanel->setGameState(GameState::Playing);
}

void MainWindow::onUndoMove()
{
    m_controller->undoMove();
    // 更新重做按钮状态
    m_controlPanel->setRedoEnabled(m_controller->canRedo());
}

void MainWindow::onRedoMove()
{
    m_controller->redoMove();
    // 更新重做按钮状态
    m_controlPanel->setRedoEnabled(m_controller->canRedo());
}

void MainWindow::onRestartGame()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认");
    msgBox.setText("确定要重新开始游戏吗？");
    msgBox.setIcon(QMessageBox::Question);
    
    QPushButton* yesBtn = msgBox.addButton("确定", QMessageBox::YesRole);
    QPushButton* noBtn = msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.setDefaultButton(noBtn);
    
    msgBox.exec();
    
    if (msgBox.clickedButton() == yesBtn) {
        onStartGame();
    }
}

void MainWindow::onBoardUpdated()
{
    m_board->setBoardData(m_controller->getBoardData());
}

void MainWindow::onGameOver(GameState state)
{
    m_board->setInteractive(false);
    m_controlPanel->setGameState(state);
    m_controlPanel->setGameEnded(); // 游戏结束，允许切换模式
    
    QString message;
    switch (state) {
        case GameState::BlackWin:
            message = "黑棋获胜！";
            break;
        case GameState::WhiteWin:
            message = "白棋获胜！";
            break;
        case GameState::Draw:
            message = "平局！";
            break;
        default:
            return;
    }
    
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("游戏结束");
    msgBox.setText(message);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.addButton("确定", QMessageBox::AcceptRole);
    msgBox.exec();
}

void MainWindow::onCurrentPlayerChanged(Player player)
{
    m_controlPanel->setCurrentPlayer(player);
    m_board->setCurrentPlayer(player);
}

void MainWindow::onCellClicked(int row, int col)
{
    m_controller->makeMove(row, col);
    // 有新落子后清空重做栈，禁用重做按钮
    m_controlPanel->setRedoEnabled(false);
}

void MainWindow::onSaveGame()
{
    m_controller->saveGame();
    
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("保存成功");
    msgBox.setText("游戏已保存到本地，下次启动可加载！");
    msgBox.setIcon(QMessageBox::Information);
    msgBox.addButton("确定", QMessageBox::AcceptRole);
    msgBox.exec();
}

void MainWindow::onLoadGame()
{
    if (m_controller->loadGame()) {
        m_board->setInteractive(true);
        m_controlPanel->setGameStarted(true);
        m_controlPanel->setGameState(m_controller->getGameState());
        m_controlPanel->setCurrentPlayer(m_controller->getCurrentPlayer());
        m_controlPanel->setRedoEnabled(m_controller->canRedo());
        
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("加载成功");
        msgBox.setText("游戏已成功加载！");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.addButton("确定", QMessageBox::AcceptRole);
        msgBox.exec();
    } else {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("加载失败");
        msgBox.setText("未找到存档文件！");
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.addButton("确定", QMessageBox::AcceptRole);
        msgBox.exec();
    }
}

void MainWindow::onShowStats()
{
    const PlayerStats& blackStats = m_controller->getPlayerStats(Player::Black);
    const PlayerStats& whiteStats = m_controller->getPlayerStats(Player::White);
    
    double blackWinRate = blackStats.totalGames > 0 
        ? (blackStats.winCount * 100.0 / blackStats.totalGames) : 0.0;
    double whiteWinRate = whiteStats.totalGames > 0 
        ? (whiteStats.winCount * 100.0 / whiteStats.totalGames) : 0.0;
    
    QString statsText = QString(
        "<h3>玩家统计数据</h3>"
        "<table width='100%' cellpadding='4'>"
        "<tr><th width='40%'></th><th width='30%' style='color:#2c3e50;'>黑棋</th><th width='30%' style='color:#2c3e50;'>白棋</th></tr>"
        "<tr><td>总对局数</td><td align='center'>%1</td><td align='center'>%2</td></tr>"
        "<tr><td>胜利次数</td><td align='center'>%3</td><td align='center'>%4</td></tr>"
        "<tr><td>失败次数</td><td align='center'>%5</td><td align='center'>%6</td></tr>"
        "<tr><td>平局次数</td><td align='center'>%7</td><td align='center'>%8</td></tr>"
        "<tr><td>胜率</td><td align='center'>%9%</td><td align='center'>%10%</td></tr>"
        "<tr><td>当前连胜</td><td align='center'>%11</td><td align='center'>%12</td></tr>"
        "<tr><td>最大连胜</td><td align='center'>%13</td><td align='center'>%14</td></tr>"
        "</table>"
    ).arg(blackStats.totalGames).arg(whiteStats.totalGames)
     .arg(blackStats.winCount).arg(whiteStats.winCount)
     .arg(blackStats.loseCount).arg(whiteStats.loseCount)
     .arg(blackStats.drawCount).arg(whiteStats.drawCount)
     .arg(QString::number(blackWinRate, 'f', 1)).arg(QString::number(whiteWinRate, 'f', 1))
     .arg(blackStats.currentWinStreak).arg(whiteStats.currentWinStreak)
     .arg(blackStats.maxWinStreak).arg(whiteStats.maxWinStreak);
    
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("玩家统计");
    msgBox.setText(statsText);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.addButton("确定", QMessageBox::AcceptRole);
    msgBox.exec();
}

} // namespace Gomoku
