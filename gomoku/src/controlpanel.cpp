#include "controlpanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>

namespace Gomoku {

ControlPanel::ControlPanel(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
    setupStyles();
}

void ControlPanel::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    
    // 标题
    m_titleLabel = new QLabel("五子棋");
    m_titleLabel->setObjectName("titleLabel");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_titleLabel);
    
    // 游戏模式选择
    QGroupBox* modeGroup = new QGroupBox("游戏模式");
    modeGroup->setObjectName("modeGroup");
    QVBoxLayout* modeLayout = new QVBoxLayout(modeGroup);
    
    m_modeGroup = new QButtonGroup(this);
    m_pvpRadio = new QRadioButton("人人对战 (PVP)");
    m_pveRadio = new QRadioButton("人机对战 (PVE)");
    m_pvpRadio->setChecked(true);
    
    m_modeGroup->addButton(m_pvpRadio, 0);
    m_modeGroup->addButton(m_pveRadio, 1);
    
    modeLayout->addWidget(m_pvpRadio);
    modeLayout->addWidget(m_pveRadio);
    mainLayout->addWidget(modeGroup);
    
    // 当前玩家显示
    QGroupBox* statusGroup = new QGroupBox("游戏状态");
    statusGroup->setObjectName("statusGroup");
    QVBoxLayout* statusLayout = new QVBoxLayout(statusGroup);
    
    QHBoxLayout* playerLayout = new QHBoxLayout();
    m_currentPlayerLabel = new QLabel("当前玩家：");
    m_playerIndicator = new QLabel();
    m_playerIndicator->setObjectName("playerIndicator");
    m_playerIndicator->setFixedSize(24, 24);
    playerLayout->addWidget(m_currentPlayerLabel);
    playerLayout->addWidget(m_playerIndicator);
    playerLayout->addStretch();
    
    m_statusLabel = new QLabel("点击「开始游戏」");
    m_statusLabel->setObjectName("statusLabel");
    m_statusLabel->setWordWrap(true);
    
    statusLayout->addLayout(playerLayout);
    statusLayout->addWidget(m_statusLabel);
    mainLayout->addWidget(statusGroup);
    
    // 操作按钮
    QGroupBox* actionGroup = new QGroupBox("操作");
    actionGroup->setObjectName("actionGroup");
    QVBoxLayout* actionLayout = new QVBoxLayout(actionGroup);
    actionLayout->setSpacing(8);
    actionLayout->setContentsMargins(12, 16, 12, 16);
    
    m_startButton = new QPushButton("开始游戏");
    m_startButton->setObjectName("startButton");
    m_startButton->setCursor(Qt::PointingHandCursor);
    
    m_undoButton = new QPushButton("悔棋");
    m_undoButton->setObjectName("undoButton");
    m_undoButton->setCursor(Qt::PointingHandCursor);
    m_undoButton->setEnabled(false);
    
    m_redoButton = new QPushButton("重做");
    m_redoButton->setObjectName("redoButton");
    m_redoButton->setCursor(Qt::PointingHandCursor);
    m_redoButton->setEnabled(false);
    
    m_restartButton = new QPushButton("重新开始");
    m_restartButton->setObjectName("restartButton");
    m_restartButton->setCursor(Qt::PointingHandCursor);
    m_restartButton->setEnabled(false);
    
    m_saveButton = new QPushButton("保存游戏");
    m_saveButton->setObjectName("saveButton");
    m_saveButton->setCursor(Qt::PointingHandCursor);
    m_saveButton->setEnabled(false);
    
    m_loadButton = new QPushButton("加载游戏");
    m_loadButton->setObjectName("loadButton");
    m_loadButton->setCursor(Qt::PointingHandCursor);
    
    m_statsButton = new QPushButton("玩家统计");
    m_statsButton->setObjectName("statsButton");
    m_statsButton->setCursor(Qt::PointingHandCursor);
    
    actionLayout->addWidget(m_startButton);
    actionLayout->addWidget(m_undoButton);
    actionLayout->addWidget(m_redoButton);
    actionLayout->addWidget(m_restartButton);
    actionLayout->addWidget(m_saveButton);
    actionLayout->addWidget(m_loadButton);
    actionLayout->addWidget(m_statsButton);
    mainLayout->addWidget(actionGroup);
    
    // 弹性空间
    mainLayout->addStretch();
    
    // 版权信息
    QLabel* copyrightLabel = new QLabel("© 2024 Gomoku Game");
    copyrightLabel->setObjectName("copyrightLabel");
    copyrightLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(copyrightLabel);
    
    // 连接信号
    connect(m_startButton, &QPushButton::clicked, this, &ControlPanel::startGameClicked);
    connect(m_undoButton, &QPushButton::clicked, this, &ControlPanel::undoClicked);
    connect(m_redoButton, &QPushButton::clicked, this, &ControlPanel::redoClicked);
    connect(m_restartButton, &QPushButton::clicked, this, &ControlPanel::restartClicked);
    connect(m_saveButton, &QPushButton::clicked, this, &ControlPanel::saveGameClicked);
    connect(m_loadButton, &QPushButton::clicked, this, &ControlPanel::loadGameClicked);
    connect(m_statsButton, &QPushButton::clicked, this, &ControlPanel::showStatsClicked);
}

void ControlPanel::setupStyles()
{
    setStyleSheet(R"(
        QWidget {
            font-family: "Microsoft YaHei", "PingFang SC", sans-serif;
        }
        
        #titleLabel {
            font-size: 28px;
            font-weight: bold;
            color: #2c3e50;
            padding: 8px;
        }
        
        QGroupBox {
            font-size: 14px;
            font-weight: bold;
            color: #34495e;
            border: 1px solid #bdc3c7;
            border-radius: 8px;
            margin-top: 12px;
            padding-top: 8px;
            background-color: #ffffff;
        }
        
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 8px;
        }
        
        QRadioButton {
            font-size: 13px;
            color: #2c3e50;
            padding: 4px;
        }
        
        QRadioButton::indicator {
            width: 16px;
            height: 16px;
        }
        
        #currentPlayerLabel, #statusLabel {
            font-size: 13px;
            color: #2c3e50;
        }
        
        #statusLabel {
            font-weight: bold;
            padding: 4px;
        }
        
        #playerIndicator {
            border-radius: 12px;
            border: 2px solid #7f8c8d;
        }
        
        QPushButton {
            font-size: 13px;
            font-weight: bold;
            padding: 8px 16px;
            border-radius: 8px;
            border: none;
            min-height: 36px;
        }
        
        #startButton {
            background-color: #4CAF50;
            color: white;
        }
        
        #startButton:hover {
            background-color: #45a049;
        }
        
        #startButton:pressed {
            background-color: #3d8b40;
        }
        
        #startButton:disabled {
            background-color: #a5d6a7;
        }
        
        #undoButton {
            background-color: #2196F3;
            color: white;
        }
        
        #undoButton:hover {
            background-color: #1e88e5;
        }
        
        #undoButton:pressed {
            background-color: #1976d2;
        }
        
        #undoButton:disabled {
            background-color: #90caf9;
        }
        
        #restartButton {
            background-color: #ff9800;
            color: white;
        }
        
        #restartButton:hover {
            background-color: #f57c00;
        }
        
        #restartButton:pressed {
            background-color: #ef6c00;
        }
        
        #restartButton:disabled {
            background-color: #ffcc80;
        }
        
        #redoButton {
            background-color: #9C27B0;
            color: white;
        }
        
        #redoButton:hover {
            background-color: #7B1FA2;
        }
        
        #redoButton:pressed {
            background-color: #6A1B9A;
        }
        
        #redoButton:disabled {
            background-color: #CE93D8;
        }
        
        #saveButton {
            background-color: #FFC107;
            color: #212121;
        }
        
        #saveButton:hover {
            background-color: #FFB300;
        }
        
        #saveButton:pressed {
            background-color: #FFA000;
        }
        
        #saveButton:disabled {
            background-color: #FFE082;
        }
        
        #loadButton {
            background-color: #00BCD4;
            color: white;
        }
        
        #loadButton:hover {
            background-color: #00ACC1;
        }
        
        #loadButton:pressed {
            background-color: #0097A7;
        }
        
        #statsButton {
            background-color: #8BC34A;
            color: white;
        }
        
        #statsButton:hover {
            background-color: #7CB342;
        }
        
        #statsButton:pressed {
            background-color: #689F38;
        }
        
        #copyrightLabel {
            font-size: 11px;
            color: #95a5a6;
        }
    )");
}

void ControlPanel::setCurrentPlayer(Player player)
{
    QString bgColor = (player == Player::Black) ? "#1a1a1a" : "#f5f5f5";
    QString borderColor = (player == Player::Black) ? "#1a1a1a" : "#7f8c8d";
    
    m_playerIndicator->setStyleSheet(QString(
        "background-color: %1; border: 2px solid %2; border-radius: 12px;"
    ).arg(bgColor, borderColor));
    
    m_currentPlayerLabel->setText(QString("当前玩家：%1").arg(playerName(player)));
}

void ControlPanel::setGameState(GameState state)
{
    QString statusText;
    QString statusColor = "#2c3e50";
    
    switch (state) {
        case GameState::NotStarted:
            statusText = "点击「开始游戏」";
            break;
        case GameState::Playing:
            statusText = "游戏进行中...";
            statusColor = "#27ae60";
            break;
        case GameState::BlackWin:
            statusText = "🎉 黑棋获胜！";
            statusColor = "#e74c3c";
            break;
        case GameState::WhiteWin:
            statusText = "🎉 白棋获胜！";
            statusColor = "#e74c3c";
            break;
        case GameState::Draw:
            statusText = "🤝 平局！";
            statusColor = "#f39c12";
            break;
    }
    
    m_statusLabel->setText(statusText);
    m_statusLabel->setStyleSheet(QString("color: %1; font-weight: bold; padding: 4px;").arg(statusColor));
}

GameMode ControlPanel::getSelectedMode() const
{
    return m_pveRadio->isChecked() ? GameMode::PVE : GameMode::PVP;
}

void ControlPanel::setGameStarted(bool started)
{
    m_startButton->setEnabled(!started);
    m_undoButton->setEnabled(started);
    m_redoButton->setEnabled(started);
    m_restartButton->setEnabled(started);
    m_saveButton->setEnabled(started);
    // 游戏进行中禁止切换模式
    m_pvpRadio->setEnabled(!started);
    m_pveRadio->setEnabled(!started);
}

void ControlPanel::setGameEnded()
{
    m_startButton->setEnabled(true);
    m_undoButton->setEnabled(false);
    m_redoButton->setEnabled(false);
    m_restartButton->setEnabled(false);
    m_saveButton->setEnabled(false);
    m_pvpRadio->setEnabled(true);
    m_pveRadio->setEnabled(true);
}

// 设置重做按钮状态
void ControlPanel::setRedoEnabled(bool enabled) {
    m_redoButton->setEnabled(enabled);
}

} // namespace Gomoku
