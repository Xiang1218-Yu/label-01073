#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <QObject>
#include "types.h"

namespace Gomoku {

class GameLogic : public QObject {
    Q_OBJECT

public:
    explicit GameLogic(QObject *parent = nullptr);
    
    // 重置棋盘
    void reset();
    
    // 落子
    bool placePiece(int row, int col, Player player);
    
    // 检查是否有效落子位置
    bool isValidMove(int row, int col) const;
    
    // 检查胜利（返回获胜玩家，None 表示未结束）
    Player checkWin(int row, int col) const;
    
    // 检查是否平局
    bool isDraw() const;
    
    // 获取棋盘数据
    const BoardData& getBoardData() const { return m_board; }
    
    // 获取指定位置的棋子
    Player getPiece(int row, int col) const;
    
    // 撤销一步
    bool undoMove();
    
    // 重做一步
    bool redoMove();
    
    // 是否可以撤销
    bool canUndo() const;
    
    // 是否可以重做
    bool canRedo() const;
    
    // 获取历史记录
    const QVector<Move>& getHistory() const { return m_history; }
    
    // 获取当前历史索引
    int getHistoryIndex() const { return m_historyIndex; }
    
    // 根据历史记录恢复棋盘状态
    void restoreFromHistory(const QVector<Move>& history, int index);

private:
    // 检查某方向是否连成五子
    int countDirection(int row, int col, int dRow, int dCol, Player player) const;
    
    // 根据索引重建棋盘
    void rebuildBoardFromHistory();
    
    BoardData m_board;           // 棋盘数据
    QVector<Move> m_history;     // 完整历史记录
    int m_historyIndex;          // 当前历史索引（-1表示无历史）
    int m_moveCount;             // 当前落子数
};

} // namespace Gomoku

#endif // GAMELOGIC_H
