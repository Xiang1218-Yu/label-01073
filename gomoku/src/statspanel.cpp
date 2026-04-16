#include "statspanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>

namespace Gomoku {

StatsPanel::StatsPanel(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    setupStyles();
    resetStats();
}

void StatsPanel::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    // 标题
    m_titleLabel = new QLabel("对战统计");
    m_titleLabel->setObjectName("statsTitleLabel");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_titleLabel);
    
    // 统计内容
    QGroupBox* statsGroup = new QGroupBox();
    statsGroup->setObjectName("statsGroup");
    statsGroup->setFlat(true);
    QVBoxLayout* statsLayout = new QVBoxLayout(statsGroup);
    statsLayout->setSpacing(6);
    
    // 总对局数
    QHBoxLayout* totalLayout = new QHBoxLayout();
    QLabel* totalLabel = new QLabel("总对局：");
    totalLabel->setObjectName("statsLabel");
    m_totalGamesLabel = new QLabel("0");
    m_totalGamesLabel->setObjectName("statsValueLabel");
    totalLayout->addWidget(totalLabel);
    totalLayout->addWidget(m_totalGamesLabel);
    totalLayout->addStretch();
    statsLayout->addLayout(totalLayout);
    
    // 黑棋获胜
    QHBoxLayout* blackLayout = new QHBoxLayout();
    QLabel* blackLabel = new QLabel("黑棋胜：");
    blackLabel->setObjectName("statsLabel");
    m_blackWinsLabel = new QLabel("0");
    m_blackWinsLabel->setObjectName("blackValueLabel");
    blackLayout->addWidget(blackLabel);
    blackLayout->addWidget(m_blackWinsLabel);
    blackLayout->addStretch();
    statsLayout->addLayout(blackLayout);
    
    // 黑棋胜率条
    m_blackWinRateBar = new QProgressBar();
    m_blackWinRateBar->setObjectName("blackWinRateBar");
    m_blackWinRateBar->setFixedHeight(8);
    m_blackWinRateBar->setTextVisible(false);
    statsLayout->addWidget(m_blackWinRateBar);
    
    // 白棋获胜
    QHBoxLayout* whiteLayout = new QHBoxLayout();
    QLabel* whiteLabel = new QLabel("白棋胜：");
    whiteLabel->setObjectName("statsLabel");
    m_whiteWinsLabel = new QLabel("0");
    m_whiteWinsLabel->setObjectName("whiteValueLabel");
    whiteLayout->addWidget(whiteLabel);
    whiteLayout->addWidget(m_whiteWinsLabel);
    whiteLayout->addStretch();
    statsLayout->addLayout(whiteLayout);
    
    // 白棋胜率条
    m_whiteWinRateBar = new QProgressBar();
    m_whiteWinRateBar->setObjectName("whiteWinRateBar");
    m_whiteWinRateBar->setFixedHeight(8);
    m_whiteWinRateBar->setTextVisible(false);
    statsLayout->addWidget(m_whiteWinRateBar);
    
    // 平局
    QHBoxLayout* drawLayout = new QHBoxLayout();
    QLabel* drawLabel = new QLabel("平局：");
    drawLabel->setObjectName("statsLabel");
    m_drawsLabel = new QLabel("0");
    m_drawsLabel->setObjectName("drawValueLabel");
    drawLayout->addWidget(drawLabel);
    drawLayout->addWidget(m_drawsLabel);
    drawLayout->addStretch();
    statsLayout->addLayout(drawLayout);
    
    // 胜率显示
    QHBoxLayout* rateLayout = new QHBoxLayout();
    m_blackWinRateLabel = new QLabel("黑棋胜率：0%");
    m_blackWinRateLabel->setObjectName("winRateLabel");
    m_whiteWinRateLabel = new QLabel("白棋胜率：0%");
    m_whiteWinRateLabel->setObjectName("winRateLabel");
    rateLayout->addWidget(m_blackWinRateLabel);
    rateLayout->addStretch();
    rateLayout->addWidget(m_whiteWinRateLabel);
    statsLayout->addLayout(rateLayout);
    
    mainLayout->addWidget(statsGroup);
    mainLayout->addStretch();
}

void StatsPanel::setupStyles()
{
    setStyleSheet(R"(
        #statsTitleLabel {
            font-size: 18px;
            font-weight: bold;
            color: #2c3e50;
            padding: 4px;
        }
        
        #statsGroup {
            border: none;
            margin: 0;
            padding: 0;
        }
        
        #statsLabel {
            font-size: 13px;
            color: #34495e;
        }
        
        #statsValueLabel {
            font-size: 13px;
            font-weight: bold;
            color: #2c3e50;
        }
        
        #blackValueLabel {
            font-size: 13px;
            font-weight: bold;
            color: #1a1a1a;
        }
        
        #whiteValueLabel {
            font-size: 13px;
            font-weight: bold;
            color: #7f8c8d;
        }
        
        #drawValueLabel {
            font-size: 13px;
            font-weight: bold;
            color: #f39c12;
        }
        
        #winRateLabel {
            font-size: 11px;
            color: #7f8c8d;
        }
        
        #blackWinRateBar {
            border: none;
            border-radius: 4px;
            background-color: #ecf0f1;
        }
        
        #blackWinRateBar::chunk {
            background-color: #2c3e50;
            border-radius: 4px;
        }
        
        #whiteWinRateBar {
            border: none;
            border-radius: 4px;
            background-color: #ecf0f1;
        }
        
        #whiteWinRateBar::chunk {
            background-color: #bdc3c7;
            border-radius: 4px;
        }
    )");
}

double StatsPanel::calculateWinRate(int wins, int total) const
{
    if (total == 0) return 0.0;
    return (static_cast<double>(wins) / total) * 100.0;
}

void StatsPanel::updateStats(const PlayerStats& stats)
{
    m_totalGamesLabel->setText(QString::number(stats.totalGames));
    m_blackWinsLabel->setText(QString::number(stats.blackWins));
    m_whiteWinsLabel->setText(QString::number(stats.whiteWins));
    m_drawsLabel->setText(QString::number(stats.draws));
    
    double blackRate = calculateWinRate(stats.blackWins, stats.totalGames);
    double whiteRate = calculateWinRate(stats.whiteWins, stats.totalGames);
    
    m_blackWinRateLabel->setText(QString("黑棋胜率：%1%").arg(blackRate, 0, 'f', 1));
    m_whiteWinRateLabel->setText(QString("白棋胜率：%1%").arg(whiteRate, 0, 'f', 1));
    
    m_blackWinRateBar->setValue(static_cast<int>(blackRate));
    m_whiteWinRateBar->setValue(static_cast<int>(whiteRate));
}

void StatsPanel::resetStats()
{
    PlayerStats emptyStats;
    updateStats(emptyStats);
}

} // namespace Gomoku
