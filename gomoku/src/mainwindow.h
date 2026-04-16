#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include "gameboard.h"
#include "controlpanel.h"
#include "gamecontroller.h"
#include "spanel.h"

namespace Gomoku {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartGame();
    void onUndoMove();
    void onRedoMove();
    void onRestartGame();
    void onBoardUpdated();
    void onGameOver(GameState state);
    void onCurrentPlayerChanged(Player player);
    void onCellClicked(int row, int col);
    void onSaveGame();
    void onLoadGame();
    void onDeleteSave();
    void onStatisticsUpdated();
    void onUndoRedoStateChanged();
    void onResetStatistics();

private:
    void setupUI();
    void setupConnections();
    void setupMenuBar();
    void updateSaveList();
    
    GameBoard* m_board;
    ControlPanel* m_controlPanel;
    GameController* m_controller;
    SPanel* m_statisticsPanel;
};

} // namespace Gomoku

#endif // MAINWINDOW_H
