#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include "types.h"
#include "gamelogic.h"
#include "aiplayer.h"
#include "gamepersistence.h"

namespace Gomoku {

class GameController : public QObject {
    Q_OBJECT

public:
    explicit GameController(QObject *parent = nullptr);
    ~GameController();
    
    // 开始新游戏
    void startGame(GameMode mode);
    
    // 落子
    void makeMove(int row, int col);
    
    // 悔棋（撤销）
    void undoMove();
    
    // 重做
    void redoMove();
    
    // 是否可以撤销
    bool canUndo() const;
    
    // 是否可以重做
    bool canRedo() const;
    
    // 获取当前玩家
    Player getCurrentPlayer() const { return m_currentPlayer; }
    
    // 获取游戏状态
    GameState getGameState() const { return m_gameState; }
    
    // 获取游戏模式
    GameMode getGameMode() const { return m_gameMode; }
    
    // 获取棋盘数据
    const BoardData& getBoardData() const;
    
    // 游戏是否进行中
    bool isPlaying() const { return m_gameState == GameState::Playing; }
    
    // 获取历史记录
    const QVector<Move>& getMoveHistory() const;
    
    // 获取当前历史索引
    int getCurrentHistoryIndex() const;
    
    // 从存档数据恢复游戏
    void restoreFromSave(const GameSaveData& saveData);
    
    // 获取当前游戏存档数据
    GameSaveData getSaveData() const;

signals:
    // 棋盘更新信号
    void boardUpdated();
    
    // 游戏结束信号
    void gameOver(GameState state);
    
    // 当前玩家变更信号
    void currentPlayerChanged(Player player);
    
    // 游戏开始信号
    void gameStarted();

private slots:
    // AI 落子
    void aiMove();

private:
    // 切换玩家
    void switchPlayer();
    
    // 检查游戏结束
    void checkGameEnd(int row, int col);
    
    GameLogic* m_logic;
    AIPlayer* m_ai;
    GameMode m_gameMode;
    GameState m_gameState;
    Player m_currentPlayer;
    Player m_humanPlayer;
};

} // namespace Gomoku

#endif // GAMECONTROLLER_H
