#ifndef SPANEL_H
#define SPANEL_H

#include <QWidget>
#include <QLabel>
#include <QGroupBox>
#include <QPushButton>
#include "types.h"

namespace Gomoku {

class SPanel : public QWidget
{
    Q_OBJECT

public:
    explicit SPanel(QWidget *parent = nullptr);

    // 更新统计数据显示
    void updateStatistics(const PlayerStatistics& stats);

    // 重置统计数据显示
    void resetDisplay();

signals:
    // 重置统计数据请求信号
    void resetStatisticsRequested();

private:
    void setupUI();
    void setupStyles();

    // 统计数据标签
    QLabel* m_totalGamesLabel;
    QLabel* m_blackWinsLabel;
    QLabel* m_whiteWinsLabel;
    QLabel* m_drawsLabel;
    QLabel* m_pvpGamesLabel;
    QLabel* m_pveGamesLabel;
    QLabel* m_blackWinRateLabel;
    QLabel* m_whiteWinRateLabel;

    // 重置按钮
    QPushButton* m_resetButton;
};

} // namespace Gomoku

#endif // SPANEL_H
