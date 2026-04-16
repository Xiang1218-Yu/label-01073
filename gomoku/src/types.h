#ifndef TYPES_H
#define TYPES_H

#include <QPoint>
#include <QVector>
#include <QString>
#include <QDateTime>

namespace Gomoku {

// 棋盘大小
constexpr int BOARD_SIZE = 15;

// 格子大小（像素）
constexpr int CELL_SIZE = 40;

// 棋子半径
constexpr int PIECE_RADIUS = 18;

// 棋盘边距
constexpr int BOARD_MARGIN = 30;

// 玩家枚举
enum class Player {
    None = 0,
    Black = 1,
    White = 2
};

// 游戏模式
enum class GameMode {
    PVP,    // 人人对战
    PVE     // 人机对战
};

// 游戏状态
enum class GameState {
    NotStarted,
    Playing,
    BlackWin,
    WhiteWin,
    Draw
};

// 落子记录
struct Move {
    int row;
    int col;
    Player player;
    
    Move(int r = -1, int c = -1, Player p = Player::None)
        : row(r), col(c), player(p) {}
};

// 棋盘状态类型
using BoardData = QVector<QVector<Player>>;

// 玩家统计数据结构
struct PlayerStatistics {
    int totalGames;       // 总对局数
    int blackWins;        // 黑棋获胜次数
    int whiteWins;        // 白棋获胜次数
    int draws;            // 平局次数
    int pvpGames;         // 人人对局数
    int pveGames;         // 人机对局数
    
    PlayerStatistics()
        : totalGames(0), blackWins(0), whiteWins(0), draws(0)
        , pvpGames(0), pveGames(0) {}
    
    // 计算胜率
    double getWinRate(Player player) const {
        if (totalGames == 0) return 0.0;
        int wins = (player == Player::Black) ? blackWins : whiteWins;
        return static_cast<double>(wins) / totalGames * 100.0;
    }
};

// 游戏存档数据结构
struct GameSaveData {
    QString saveName;              // 存档名称
    QDateTime saveTime;            // 存档时间
    GameMode gameMode;             // 游戏模式
    GameState gameState;           // 游戏状态
    Player currentPlayer;          // 当前玩家
    Player humanPlayer;            // 人类玩家（PVE模式）
    QVector<Move> moveHistory;     // 落子历史
    int historyIndex;              // 当前历史索引（用于撤销重做）
    
    GameSaveData()
        : gameMode(GameMode::PVP)
        , gameState(GameState::NotStarted)
        , currentPlayer(Player::Black)
        , humanPlayer(Player::Black)
        , historyIndex(-1) {}
};

// 获取对手
inline Player getOpponent(Player p) {
    if (p == Player::Black) return Player::White;
    if (p == Player::White) return Player::Black;
    return Player::None;
}

// 玩家名称
inline QString playerName(Player p) {
    switch (p) {
        case Player::Black: return "黑棋";
        case Player::White: return "白棋";
        default: return "无";
    }
}

} // namespace Gomoku

#endif // TYPES_H
