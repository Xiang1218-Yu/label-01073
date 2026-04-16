#ifndef GAMEPERSISTENCE_H
#define GAMEPERSISTENCE_H

#include <QObject>
#include <QJsonObject>
#include "types.h"

namespace Gomoku {

// 玩家统计数据结构
struct PlayerStats {
    int blackWins;      // 黑棋获胜次数
    int whiteWins;      // 白棋获胜次数
    int draws;          // 平局次数
    int totalGames;     // 总对局数
    
    PlayerStats() : blackWins(0), whiteWins(0), draws(0), totalGames(0) {}
};

// 游戏存档数据结构
struct GameSaveData {
    BoardData boardData;            // 棋盘数据
    QVector<Move> moveHistory;      // 落子历史
    int currentHistoryIndex;        // 当前历史索引（用于撤销重做）
    Player currentPlayer;           // 当前玩家
    GameState gameState;            // 游戏状态
    GameMode gameMode;              // 游戏模式
    QString saveTime;               // 存档时间
    
    GameSaveData() : currentHistoryIndex(-1), currentPlayer(Player::None), 
                     gameState(GameState::NotStarted), gameMode(GameMode::PVP) {}
};

class GamePersistence : public QObject {
    Q_OBJECT

public:
    explicit GamePersistence(QObject *parent = nullptr);
    
    // 保存游戏存档
    bool saveGame(const GameSaveData& saveData, const QString& slotName = "autosave");
    
    // 加载游戏存档
    bool loadGame(GameSaveData& saveData, const QString& slotName = "autosave");
    
    // 删除存档
    bool deleteSave(const QString& slotName);
    
    // 检查存档是否存在
    bool hasSave(const QString& slotName = "autosave") const;
    
    // 获取所有存档列表
    QStringList getSaveList() const;
    
    // 保存玩家统计数据
    bool savePlayerStats(const PlayerStats& stats);
    
    // 加载玩家统计数据
    bool loadPlayerStats(PlayerStats& stats);
    
    // 更新统计数据（游戏结束时调用）
    void updateStats(GameState result);
    
    // 获取当前统计数据
    const PlayerStats& getCurrentStats() const { return m_currentStats; }

private:
    // 获取存档文件路径
    QString getSaveFilePath(const QString& slotName) const;
    
    // 获取统计数据文件路径
    QString getStatsFilePath() const;
    
    // 确保数据目录存在
    void ensureDataDirectory() const;
    
    // 棋盘数据转JSON
    QJsonObject boardDataToJson(const BoardData& board) const;
    
    // JSON转棋盘数据
    BoardData jsonToBoardData(const QJsonObject& json) const;
    
    // 历史记录转JSON
    QJsonArray historyToJson(const QVector<Move>& history) const;
    
    // JSON转历史记录
    QVector<Move> jsonToHistory(const QJsonArray& json) const;
    
    PlayerStats m_currentStats;  // 当前统计数据
};

} // namespace Gomoku

#endif // GAMEPERSISTENCE_H
