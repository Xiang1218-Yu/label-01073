#ifndef STATSPANEL_H
#define STATSPANEL_H

#include <QWidget>
#include <QLabel>
#include <QProgressBar>
#include "gamepersistence.h"

namespace Gomoku {

class StatsPanel : public QWidget {
    Q_OBJECT

public:
    explicit StatsPanel(QWidget *parent = nullptr);
    
    // 更新统计数据显示
    void updateStats(const PlayerStats& stats);
    
    // 重置统计数据显示
    void resetStats();

private:
    void setupUI();
    void setupStyles();
    
    // 计算胜率
    double calculateWinRate(int wins, int total) const;
    
    QLabel* m_titleLabel;           // 标题
    QLabel* m_totalGamesLabel;      // 总对局数标签
    QLabel* m_blackWinsLabel;       // 黑棋获胜数标签
    QLabel* m_whiteWinsLabel;       // 白棋获胜数标签
    QLabel* m_drawsLabel;           // 平局数标签
    QLabel* m_blackWinRateLabel;    // 黑棋胜率标签
    QLabel* m_whiteWinRateLabel;    // 白棋胜率标签
    QProgressBar* m_blackWinRateBar; // 黑棋胜率进度条
    QProgressBar* m_whiteWinRateBar; // 白棋胜率进度条
};

} // namespace Gomoku

#endif // STATSPANEL_H
