#include "mainwindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QApplication>
#include <QInputDialog>

namespace Gomoku {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_board(new GameBoard(this))
    , m_controlPanel(new ControlPanel(this))
    , m_controller(new GameController(this))
    , m_statisticsPanel(new SPanel(this))
{
    setupUI();
    setupConnections();
    setupMenuBar();
    updateSaveList();
    onStatisticsUpdated();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    // 设置窗口属性 - 调整窗口大小以容纳统计面板
    setWindowTitle("五子棋 - Gomoku");
    setFixedSize(1280, 800);
    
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
    
    // 右侧面板容器（控制面板 + 统计面板）
    QWidget* rightContainer = new QWidget();
    QVBoxLayout* rightLayout = new QVBoxLayout(rightContainer);
    rightLayout->setSpacing(12);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    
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
    
    // 统计面板容器
    QWidget* statsContainer = new QWidget();
    statsContainer->setObjectName("statsContainer");
    statsContainer->setFixedWidth(300);
    statsContainer->setStyleSheet(R"(
        #statsContainer {
            background-color: #f8f9fa;
            border-radius: 12px;
            border: 1px solid #dee2e6;
        }
    )");
    
    QVBoxLayout* statsLayout = new QVBoxLayout(statsContainer);
    statsLayout->setContentsMargins(0, 0, 0, 0);
    statsLayout->addWidget(m_statisticsPanel);
    
    // 添加到右侧布局
    rightLayout->addWidget(panelContainer);
    rightLayout->addWidget(statsContainer);
    
    // 添加到主布局
    mainLayout->addWidget(boardContainer);
    mainLayout->addWidget(rightContainer);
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
    connect(m_controlPanel, &ControlPanel::deleteSaveClicked, 
            this, &MainWindow::onDeleteSave);
    
    // 游戏控制器信号
    connect(m_controller, &GameController::boardUpdated, 
            this, &MainWindow::onBoardUpdated);
    connect(m_controller, &GameController::gameOver, 
            this, &MainWindow::onGameOver);
    connect(m_controller, &GameController::currentPlayerChanged, 
            this, &MainWindow::onCurrentPlayerChanged);
    connect(m_controller, &GameController::statisticsUpdated, 
            this, &MainWindow::onStatisticsUpdated);
    connect(m_controller, &GameController::undoRedoStateChanged, 
            this, &MainWindow::onUndoRedoStateChanged);
    
    // 统计面板信号
    connect(m_statisticsPanel, &SPanel::resetStatisticsRequested, 
            this, &MainWindow::onResetStatistics);
    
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
}

void MainWindow::onRedoMove()
{
    m_controller->redoMove();
}

void MainWindow::onSaveGame()
{
    if (!m_controller->isPlaying()) {
        QMessageBox::warning(this, "提示", "当前没有进行中的游戏可保存！");
        return;
    }
    
    bool ok;
    QString saveName = QInputDialog::getText(this, "保存游戏", 
        "请输入存档名称：", QLineEdit::Normal, "", &ok);
    
    if (ok && !saveName.isEmpty()) {
        if (m_controller->saveGame(saveName)) {
            QMessageBox::information(this, "成功", "游戏已保存！");
            updateSaveList();
        } else {
            QMessageBox::critical(this, "错误", "保存失败！");
        }
    }
}

void MainWindow::onLoadGame()
{
    QString saveName = m_controlPanel->getSelectedSave();
    if (saveName.isEmpty()) {
        QMessageBox::warning(this, "提示", "请选择要加载的存档！");
        return;
    }
    
    if (m_controller->loadGame(saveName)) {
        m_board->setBoardData(m_controller->getBoardData());
        m_board->setInteractive(true);
        m_controlPanel->setGameStarted(true);
        m_controlPanel->setGameState(GameState::Playing);
        m_controlPanel->setCurrentPlayer(m_controller->getCurrentPlayer());
        m_board->setCurrentPlayer(m_controller->getCurrentPlayer());
        QMessageBox::information(this, "成功", "游戏已加载！");
    } else {
        QMessageBox::critical(this, "错误", "加载失败！");
    }
}

void MainWindow::onDeleteSave()
{
    QString saveName = m_controlPanel->getSelectedSave();
    if (saveName.isEmpty()) {
        QMessageBox::warning(this, "提示", "请选择要删除的存档！");
        return;
    }
    
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认删除");
    msgBox.setText(QString("确定要删除存档 \"%1\" 吗？").arg(saveName));
    msgBox.setIcon(QMessageBox::Question);
    
    QPushButton* yesBtn = msgBox.addButton("删除", QMessageBox::YesRole);
    QPushButton* noBtn = msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.setDefaultButton(noBtn);
    
    msgBox.exec();
    
    if (msgBox.clickedButton() == yesBtn) {
        if (m_controller->deleteSave(saveName)) {
            QMessageBox::information(this, "成功", "存档已删除！");
            updateSaveList();
        } else {
            QMessageBox::critical(this, "错误", "删除失败！");
        }
    }
}

void MainWindow::onStatisticsUpdated()
{
    m_statisticsPanel->updateStatistics(m_controller->getStatistics());
}

void MainWindow::onUndoRedoStateChanged()
{
    m_controlPanel->setUndoEnabled(m_controller->canUndo());
    m_controlPanel->setRedoEnabled(m_controller->canRedo());
}

void MainWindow::onResetStatistics()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认重置");
    msgBox.setText("确定要重置所有统计数据吗？此操作不可恢复！");
    msgBox.setIcon(QMessageBox::Warning);
    
    QPushButton* yesBtn = msgBox.addButton("重置", QMessageBox::YesRole);
    QPushButton* noBtn = msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.setDefaultButton(noBtn);
    
    msgBox.exec();
    
    if (msgBox.clickedButton() == yesBtn) {
        m_controller->resetStatistics();
        QMessageBox::information(this, "成功", "统计数据已重置！");
    }
}

void MainWindow::updateSaveList()
{
    QStringList saves = m_controller->getSaveList();
    m_controlPanel->updateSaveList(saves);
}

} // namespace Gomoku
