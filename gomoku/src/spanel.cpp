#include "spanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>

namespace Gomoku {

SPanel::SPanel(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    setupStyles();
    resetDisplay();
}

void SPanel::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(12, 12, 12, 12);

    // 统计面板标题
    QLabel* titleLabel = new QLabel("📊 战绩统计");
    titleLabel->setObjectName("statsTitle");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // 统计数据分组
    QGroupBox* statsGroup = new QGroupBox("对战统计");
    statsGroup->setObjectName("statsGroup");
    QGridLayout* statsLayout = new QGridLayout(statsGroup);
    statsLayout->setSpacing(8);
    statsLayout->setContentsMargins(12, 16, 12, 12);

    // 总对局数
    QLabel* totalGamesTitle = new QLabel("总对局数:");
    totalGamesTitle->setObjectName("statsLabel");
    m_totalGamesLabel = new QLabel("0");
    m_totalGamesLabel->setObjectName("statsValue");
    statsLayout->addWidget(totalGamesTitle, 0, 0);
    statsLayout->addWidget(m_totalGamesLabel, 0, 1, Qt::AlignRight);

    // 黑棋胜
    QLabel* blackWinsTitle = new QLabel("黑棋获胜:");
    blackWinsTitle->setObjectName("statsLabel");
    m_blackWinsLabel = new QLabel("0");
    m_blackWinsLabel->setObjectName("statsValueBlack");
    statsLayout->addWidget(blackWinsTitle, 1, 0);
    statsLayout->addWidget(m_blackWinsLabel, 1, 1, Qt::AlignRight);

    // 白棋胜
    QLabel* whiteWinsTitle = new QLabel("白棋获胜:");
    whiteWinsTitle->setObjectName("statsLabel");
    m_whiteWinsLabel = new QLabel("0");
    m_whiteWinsLabel->setObjectName("statsValueWhite");
    statsLayout->addWidget(whiteWinsTitle, 2, 0);
    statsLayout->addWidget(m_whiteWinsLabel, 2, 1, Qt::AlignRight);

    // 平局
    QLabel* drawsTitle = new QLabel("平局:");
    drawsTitle->setObjectName("statsLabel");
    m_drawsLabel = new QLabel("0");
    m_drawsLabel->setObjectName("statsValueDraw");
    statsLayout->addWidget(drawsTitle, 3, 0);
    statsLayout->addWidget(m_drawsLabel, 3, 1, Qt::AlignRight);

    mainLayout->addWidget(statsGroup);

    // 游戏模式统计分组
    QGroupBox* modeGroup = new QGroupBox("模式统计");
    modeGroup->setObjectName("modeGroup");
    QGridLayout* modeLayout = new QGridLayout(modeGroup);
    modeLayout->setSpacing(8);
    modeLayout->setContentsMargins(12, 16, 12, 12);

    // 人人对战
    QLabel* pvpTitle = new QLabel("人人对战:");
    pvpTitle->setObjectName("statsLabel");
    m_pvpGamesLabel = new QLabel("0");
    m_pvpGamesLabel->setObjectName("statsValue");
    modeLayout->addWidget(pvpTitle, 0, 0);
    modeLayout->addWidget(m_pvpGamesLabel, 0, 1, Qt::AlignRight);

    // 人机对战
    QLabel* pveTitle = new QLabel("人机对战:");
    pveTitle->setObjectName("statsLabel");
    m_pveGamesLabel = new QLabel("0");
    m_pveGamesLabel->setObjectName("statsValue");
    modeLayout->addWidget(pveTitle, 1, 0);
    modeLayout->addWidget(m_pveGamesLabel, 1, 1, Qt::AlignRight);

    mainLayout->addWidget(modeGroup);

    // 胜率统计分组
    QGroupBox* rateGroup = new QGroupBox("胜率统计");
    rateGroup->setObjectName("rateGroup");
    QGridLayout* rateLayout = new QGridLayout(rateGroup);
    rateLayout->setSpacing(8);
    rateLayout->setContentsMargins(12, 16, 12, 12);

    // 黑棋胜率
    QLabel* blackRateTitle = new QLabel("黑棋胜率:");
    blackRateTitle->setObjectName("statsLabel");
    m_blackWinRateLabel = new QLabel("0.0%");
    m_blackWinRateLabel->setObjectName("statsRateBlack");
    rateLayout->addWidget(blackRateTitle, 0, 0);
    rateLayout->addWidget(m_blackWinRateLabel, 0, 1, Qt::AlignRight);

    // 白棋胜率
    QLabel* whiteRateTitle = new QLabel("白棋胜率:");
    whiteRateTitle->setObjectName("statsLabel");
    m_whiteWinRateLabel = new QLabel("0.0%");
    m_whiteWinRateLabel->setObjectName("statsRateWhite");
    rateLayout->addWidget(whiteRateTitle, 1, 0);
    rateLayout->addWidget(m_whiteWinRateLabel, 1, 1, Qt::AlignRight);

    mainLayout->addWidget(rateGroup);

    // 重置按钮
    m_resetButton = new QPushButton("重置统计");
    m_resetButton->setObjectName("resetStatsButton");
    m_resetButton->setCursor(Qt::PointingHandCursor);
    m_resetButton->setMinimumHeight(36);
    m_resetButton->setMinimumWidth(200);
    mainLayout->addWidget(m_resetButton);

    // 弹性空间
    mainLayout->addStretch();

    // 连接信号
    connect(m_resetButton, &QPushButton::clicked, this, &SPanel::resetStatisticsRequested);
}

void SPanel::setupStyles()
{
    setStyleSheet(R"(
        #statsTitle {
            font-size: 18px;
            font-weight: bold;
            color: #2c3e50;
            padding: 8px;
        }

        QGroupBox {
            font-size: 13px;
            font-weight: bold;
            color: #34495e;
            border: 1px solid #bdc3c7;
            border-radius: 8px;
            margin-top: 8px;
            padding-top: 8px;
            background-color: #ffffff;
        }

        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 6px;
        }

        #statsLabel {
            font-size: 12px;
            color: #7f8c8d;
        }

        #statsValue {
            font-size: 14px;
            font-weight: bold;
            color: #2c3e50;
        }

        #statsValueBlack {
            font-size: 14px;
            font-weight: bold;
            color: #1a1a1a;
        }

        #statsValueWhite {
            font-size: 14px;
            font-weight: bold;
            color: #ecf0f1;
            background-color: #95a5a6;
            padding: 2px 8px;
            border-radius: 4px;
        }

        #statsValueDraw {
            font-size: 14px;
            font-weight: bold;
            color: #f39c12;
        }

        #statsRateBlack {
            font-size: 13px;
            font-weight: bold;
            color: #1a1a1a;
        }

        #statsRateWhite {
            font-size: 13px;
            font-weight: bold;
            color: #95a5a6;
        }

        #resetStatsButton {
            font-size: 12px;
            font-weight: bold;
            padding: 8px 16px;
            border-radius: 6px;
            border: none;
            background-color: #e74c3c;
            color: white;
        }

        #resetStatsButton:hover {
            background-color: #c0392b;
        }

        #resetStatsButton:pressed {
            background-color: #a93226;
        }
    )");
}

void SPanel::updateStatistics(const PlayerStatistics& stats)
{
    m_totalGamesLabel->setText(QString::number(stats.totalGames));
    m_blackWinsLabel->setText(QString::number(stats.blackWins));
    m_whiteWinsLabel->setText(QString::number(stats.whiteWins));
    m_drawsLabel->setText(QString::number(stats.draws));
    m_pvpGamesLabel->setText(QString::number(stats.pvpGames));
    m_pveGamesLabel->setText(QString::number(stats.pveGames));

    double blackRate = stats.getWinRate(Player::Black);
    double whiteRate = stats.getWinRate(Player::White);
    m_blackWinRateLabel->setText(QString::number(blackRate, 'f', 1) + "%");
    m_whiteWinRateLabel->setText(QString::number(whiteRate, 'f', 1) + "%");
}

void SPanel::resetDisplay()
{
    PlayerStatistics emptyStats;
    updateStatistics(emptyStats);
}

} // namespace Gomoku
