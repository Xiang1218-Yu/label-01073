#ifndef TYPES_H
#define TYPES_H

#include <QPoint>
#include <QVector>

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

// 玩家统计数据
struct PlayerStats {
    int totalGames;    // 总对局数
    int winCount;      // 胜利次数
    int loseCount;     // 失败次数
    int drawCount;     // 平局次数
    int maxWinStreak;  // 最大连胜
    int currentWinStreak; // 当前连胜
    
    PlayerStats() 
        : totalGames(0), winCount(0), loseCount(0), drawCount(0),
          maxWinStreak(0), currentWinStreak(0) {}
};

// 对局存档数据
struct GameArchive {
    GameMode gameMode;         // 游戏模式
    QVector<Move> moveHistory; // 落子历史
    Player currentPlayer;      // 当前玩家
    GameState gameState;       // 游戏状态
    
    GameArchive() 
        : gameMode(GameMode::PVP), currentPlayer(Player::Black), 
          gameState(GameState::NotStarted) {}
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
