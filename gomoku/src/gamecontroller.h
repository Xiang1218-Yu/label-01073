#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include "types.h"
#include "gamelogic.h"
#include "aiplayer.h"
#include "datamanager.h"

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
    
    // 撤销一步
    void undoMove();
    
    // 重做一步
    void redoMove();
    
    // 是否可以撤销
    bool canUndo() const;
    
    // 是否可以重做
    bool canRedo() const;
    
    // 保存游戏
    bool saveGame(const QString& saveName);
    
    // 加载游戏
    bool loadGame(const QString& saveName);
    
    // 获取存档列表
    QStringList getSaveList();
    
    // 删除存档
    bool deleteSave(const QString& saveName);
    
    // 获取统计数据
    const PlayerStatistics& getStatistics() const { return m_statistics; }
    
    // 重置统计数据
    void resetStatistics();
    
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
    
    // 游戏是否已结束
    bool isGameEnded() const { 
        return m_gameState == GameState::BlackWin || 
               m_gameState == GameState::WhiteWin || 
               m_gameState == GameState::Draw; 
    }

signals:
    // 棋盘更新信号
    void boardUpdated();
    
    // 游戏结束信号
    void gameOver(GameState state);
    
    // 当前玩家变更信号
    void currentPlayerChanged(Player player);
    
    // 游戏开始信号
    void gameStarted();
    
    // 统计数据更新信号
    void statisticsUpdated();
    
    // 撤销重做状态变化信号
    void undoRedoStateChanged();

private slots:
    // AI 落子
    void aiMove();

private:
    // 切换玩家
    void switchPlayer();
    
    // 检查游戏结束
    void checkGameEnd(int row, int col);
    
    // 更新统计数据
    void updateStatistics(GameState result);
    
    // 保存统计数据
    void saveStatistics();
    
    // 加载统计数据
    void loadStatistics();
    
    GameLogic* m_logic;           // 游戏逻辑
    AIPlayer* m_ai;                // AI玩家
    DataManager* m_dataManager;    // 数据管理器
    PlayerStatistics m_statistics; // 玩家统计数据
    GameMode m_gameMode;           // 游戏模式
    GameState m_gameState;         // 游戏状态
    Player m_currentPlayer;        // 当前玩家
    Player m_humanPlayer;          // 人类玩家（PVE模式）
};

} // namespace Gomoku

#endif // GAMECONTROLLER_H
