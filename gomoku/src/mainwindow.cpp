#include "mainwindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QApplication>
#include <QDateTime>

namespace Gomoku {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_board(new GameBoard(this))
    , m_controlPanel(new ControlPanel(this))
    , m_controller(new GameController(this))
    , m_persistence(new GamePersistence(this))
    , m_statsPanel(new StatsPanel(this))
{
    setupUI();
    setupConnections();
    setupMenuBar();
    
    // 加载统计数据
    PlayerStats stats;
    if (m_persistence->loadPlayerStats(stats)) {
        m_statsPanel->updateStats(stats);
    }
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // 设置窗口属性 - 调整窗口大小以容纳统计面板
    setWindowTitle("五子棋 - Gomoku");
    setFixedSize(1200, 860);
    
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
    
    // 右侧面板容器（包含控制面板和统计面板）
    QWidget* rightPanelContainer = new QWidget();
    rightPanelContainer->setFixedWidth(260);
    
    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanelContainer);
    rightLayout->setSpacing(16);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    
    // 控制面板容器
    QWidget* controlContainer = new QWidget();
    controlContainer->setObjectName("controlContainer");
    controlContainer->setStyleSheet(R"(
        #controlContainer {
            background-color: #f8f9fa;
            border-radius: 12px;
            border: 1px solid #dee2e6;
        }
    )");
    
    QVBoxLayout* controlLayout = new QVBoxLayout(controlContainer);
    controlLayout->setContentsMargins(0, 0, 0, 0);
    controlLayout->addWidget(m_controlPanel);
    
    // 统计面板容器
    QWidget* statsContainer = new QWidget();
    statsContainer->setObjectName("statsContainer");
    statsContainer->setStyleSheet(R"(
        #statsContainer {
            background-color: #f8f9fa;
            border-radius: 12px;
            border: 1px solid #dee2e6;
            padding: 12px;
        }
    )");
    
    QVBoxLayout* statsLayout = new QVBoxLayout(statsContainer);
    statsLayout->setContentsMargins(8, 8, 8, 8);
    statsLayout->addWidget(m_statsPanel);
    
    rightLayout->addWidget(controlContainer);
    rightLayout->addWidget(statsContainer);
    
    mainLayout->addWidget(boardContainer);
    mainLayout->addWidget(rightPanelContainer);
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
    
    gameMenu->addSeparator();
    
    QAction* undoAction = gameMenu->addAction("悔棋(&U)");
    undoAction->setShortcut(QKeySequence::Undo);
    connect(undoAction, &QAction::triggered, this, &MainWindow::onUndoMove);
    
    QAction* redoAction = gameMenu->addAction("重做(&R)");
    redoAction->setShortcut(QKeySequence::Redo);
    connect(redoAction, &QAction::triggered, this, &MainWindow::onRedoMove);
    
    gameMenu->addSeparator();
    
    QAction* saveAction = gameMenu->addAction("保存游戏(&S)");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveGame);
    
    QAction* loadAction = gameMenu->addAction("读取存档(&L)");
    loadAction->setShortcut(QKeySequence::Open);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadGame);
    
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
            "<p>支持多步撤销重做、对局存档、胜负统计</p>"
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
    updateRedoButtonState();
}

void MainWindow::onUndoMove()
{
    m_controller->undoMove();
    updateRedoButtonState();
}

void MainWindow::onRedoMove()
{
    m_controller->redoMove();
    updateRedoButtonState();
}

void MainWindow::updateRedoButtonState()
{
    // 根据是否可以重做来设置按钮状态
    bool canRedo = m_controller->canRedo();
    m_controlPanel->findChild<QPushButton*>("redoButton")->setEnabled(canRedo && m_controller->isPlaying());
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

void MainWindow::onSaveGame()
{
    GameSaveData saveData = m_controller->getSaveData();
    saveData.saveTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    
    if (m_persistence->saveGame(saveData)) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("保存成功");
        msgBox.setText("游戏已成功保存！");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.addButton("确定", QMessageBox::AcceptRole);
        msgBox.exec();
    } else {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("保存失败");
        msgBox.setText("游戏保存失败，请重试！");
        msgBox.setIcon(QMessageBox::Critical);
        msgBox.addButton("确定", QMessageBox::AcceptRole);
        msgBox.exec();
    }
}

void MainWindow::onLoadGame()
{
    if (!m_persistence->hasSave()) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("提示");
        msgBox.setText("没有找到存档！");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.addButton("确定", QMessageBox::AcceptRole);
        msgBox.exec();
        return;
    }
    
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认");
    msgBox.setText("确定要读取存档吗？当前游戏进度将丢失！");
    msgBox.setIcon(QMessageBox::Question);
    
    QPushButton* yesBtn = msgBox.addButton("确定", QMessageBox::YesRole);
    QPushButton* noBtn = msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.setDefaultButton(noBtn);
    
    msgBox.exec();
    
    if (msgBox.clickedButton() == yesBtn) {
        GameSaveData saveData;
        if (m_persistence->loadGame(saveData)) {
            m_controller->restoreFromSave(saveData);
            m_board->setInteractive(true);
            m_controlPanel->setGameStarted(true);
            m_controlPanel->setGameState(saveData.gameState);
            updateRedoButtonState();
            
            QMessageBox successBox(this);
            successBox.setWindowTitle("读取成功");
            successBox.setText(QString("存档读取成功！\n存档时间：%1").arg(saveData.saveTime));
            successBox.setIcon(QMessageBox::Information);
            successBox.addButton("确定", QMessageBox::AcceptRole);
            successBox.exec();
        } else {
            QMessageBox errorBox(this);
            errorBox.setWindowTitle("读取失败");
            errorBox.setText("存档读取失败！");
            errorBox.setIcon(QMessageBox::Critical);
            errorBox.addButton("确定", QMessageBox::AcceptRole);
            errorBox.exec();
        }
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
    
    // 更新统计数据
    m_persistence->updateStats(state);
    m_statsPanel->updateStats(m_persistence->getCurrentStats());
    m_persistence->savePlayerStats(m_persistence->getCurrentStats());
    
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
}

} // namespace Gomoku
