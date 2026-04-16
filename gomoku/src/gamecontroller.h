#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include <QStack>
#include <QSettings>
#include "types.h"
#include "gamelogic.h"
#include "aiplayer.h"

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
    
    // 悔棋
    void undoMove();
    
    // 重做
    void redoMove();
    
    // 获取当前玩家
    Player getCurrentPlayer() const { return m_currentPlayer; }
    
    // 获取游戏状态
    GameState getGameState() const { return m_gameState; }
    
    // 获取游戏模式
    GameMode getGameMode() const { return m_gameMode; }
    
    // 获取棋盘数据
    const BoardData& getBoardData() const;
    
    // 获取落子历史
    const QVector<Move>& getMoveHistory() const { return m_moveHistory; }
    
    // 获取玩家统计数据
    const PlayerStats& getPlayerStats(Player player) const;
    
    // 游戏是否进行中
    bool isPlaying() const { return m_gameState == GameState::Playing; }
    
    // 是否可以撤销
    bool canUndo() const { return !m_moveHistory.isEmpty(); }
    
    // 是否可以重做
    bool canRedo() const { return !m_redoStack.isEmpty(); }
    
    // 保存游戏存档
    void saveGame() const;
    
    // 加载游戏存档
    bool loadGame();
    
    // 保存玩家统计数据
    void savePlayerStats() const;
    
    // 加载玩家统计数据
    void loadPlayerStats();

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
    
    QVector<Move> m_moveHistory; // 落子历史
    QStack<Move> m_redoStack;    // 重做栈
    
    PlayerStats m_blackStats; // 黑棋统计数据
    PlayerStats m_whiteStats; // 白棋统计数据
    
    // 更新玩家统计数据
    void updatePlayerStats(GameState result);
};

} // namespace Gomoku

#endif // GAMECONTROLLER_H
