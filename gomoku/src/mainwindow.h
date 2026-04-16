#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include "gameboard.h"
#include "controlpanel.h"
#include "gamecontroller.h"
#include "gamepersistence.h"
#include "statspanel.h"

namespace Gomoku {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartGame();
    void onUndoMove();
    void onRedoMove();           // 重做槽函数
    void onRestartGame();
    void onSaveGame();           // 存档槽函数
    void onLoadGame();           // 读档槽函数
    void onBoardUpdated();
    void onGameOver(GameState state);
    void onCurrentPlayerChanged(Player player);
    void onCellClicked(int row, int col);

private:
    void setupUI();
    void setupConnections();
    void setupMenuBar();
    
    // 更新重做按钮状态
    void updateRedoButtonState();
    
    GameBoard* m_board;
    ControlPanel* m_controlPanel;
    GameController* m_controller;
    GamePersistence* m_persistence;  // 数据持久化对象
    StatsPanel* m_statsPanel;        // 统计面板
};

} // namespace Gomoku

#endif // MAINWINDOW_H
