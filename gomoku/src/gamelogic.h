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
    
    // 悔棋
    bool undoMove();
    
    // 获取历史记录
    const QVector<Move>& getHistory() const { return m_history; }
    
    // 获取当前历史索引
    int getCurrentHistoryIndex() const { return m_currentHistoryIndex; }
    
    // 设置棋盘数据（用于读档）
    void setBoardData(const BoardData& board);
    
    // 设置历史记录（用于读档）
    void setHistory(const QVector<Move>& history, int currentIndex);
    
    // 重做
    bool redoMove();
    
    // 是否可以撤销
    bool canUndo() const;
    
    // 是否可以重做
    bool canRedo() const;
    
    // 获取落子数
    int getMoveCount() const { return m_moveCount; }

private:
    // 检查某方向是否连成五子
    int countDirection(int row, int col, int dRow, int dCol, Player player) const;
    
    BoardData m_board;
    QVector<Move> m_history;
    int m_currentHistoryIndex;  // 当前历史索引（用于撤销重做）
    int m_moveCount;
};

} // namespace Gomoku

#endif // GAMELOGIC_H
