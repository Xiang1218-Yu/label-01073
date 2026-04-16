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
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(12, 12, 12, 12);
    
    // 标题
    m_titleLabel = new QLabel("五子棋");
    m_titleLabel->setObjectName("titleLabel");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_titleLabel);
    
    // 游戏模式选择
    QGroupBox* modeGroup = new QGroupBox("游戏模式");
    modeGroup->setObjectName("modeGroup");
    QVBoxLayout* modeLayout = new QVBoxLayout(modeGroup);
    modeLayout->setSpacing(8);
    modeLayout->setContentsMargins(12, 18, 12, 12);
    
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
    statusLayout->setSpacing(8);
    statusLayout->setContentsMargins(12, 18, 12, 12);
    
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
    actionLayout->setSpacing(12);
    actionLayout->setContentsMargins(12, 18, 12, 12);
    
    m_startButton = new QPushButton("开始游戏");
    m_startButton->setObjectName("startButton");
    m_startButton->setCursor(Qt::PointingHandCursor);
    m_startButton->setMinimumHeight(38);
    m_startButton->setMinimumWidth(200);
    
    m_undoButton = new QPushButton("← 悔棋");
    m_undoButton->setObjectName("undoButton");
    m_undoButton->setCursor(Qt::PointingHandCursor);
    m_undoButton->setEnabled(false);
    m_undoButton->setMinimumHeight(36);
    m_undoButton->setMinimumWidth(200);
    
    m_redoButton = new QPushButton("重做 →");
    m_redoButton->setObjectName("redoButton");
    m_redoButton->setCursor(Qt::PointingHandCursor);
    m_redoButton->setEnabled(false);
    m_redoButton->setMinimumHeight(36);
    m_redoButton->setMinimumWidth(200);
    
    m_restartButton = new QPushButton("重新开始");
    m_restartButton->setObjectName("restartButton");
    m_restartButton->setCursor(Qt::PointingHandCursor);
    m_restartButton->setEnabled(false);
    m_restartButton->setMinimumHeight(38);
    m_restartButton->setMinimumWidth(200);
    
    actionLayout->addWidget(m_startButton);
    actionLayout->addWidget(m_undoButton);
    actionLayout->addWidget(m_redoButton);
    actionLayout->addWidget(m_restartButton);
    mainLayout->addWidget(actionGroup);
    
    // 存档管理
    QGroupBox* saveGroup = new QGroupBox("对局存档");
    saveGroup->setObjectName("saveGroup");
    QVBoxLayout* saveLayout = new QVBoxLayout(saveGroup);
    saveLayout->setSpacing(12);
    saveLayout->setContentsMargins(12, 18, 12, 12);
    
    m_saveComboBox = new QComboBox();
    m_saveComboBox->setObjectName("saveComboBox");
    m_saveComboBox->setEditable(true);
    m_saveComboBox->setPlaceholderText("输入存档名称...");
    m_saveComboBox->setMinimumHeight(32);
    m_saveComboBox->setMinimumWidth(200);
    saveLayout->addWidget(m_saveComboBox);
    
    m_saveButton = new QPushButton("保存游戏");
    m_saveButton->setObjectName("saveButton");
    m_saveButton->setCursor(Qt::PointingHandCursor);
    m_saveButton->setMinimumHeight(32);
    m_saveButton->setMinimumWidth(200);
    
    m_loadButton = new QPushButton("读取存档");
    m_loadButton->setObjectName("loadButton");
    m_loadButton->setCursor(Qt::PointingHandCursor);
    m_loadButton->setMinimumHeight(32);
    m_loadButton->setMinimumWidth(200);
    
    m_deleteButton = new QPushButton("删除存档");
    m_deleteButton->setObjectName("deleteButton");
    m_deleteButton->setCursor(Qt::PointingHandCursor);
    m_deleteButton->setMinimumHeight(32);
    m_deleteButton->setMinimumWidth(200);
    
    saveLayout->addWidget(m_saveButton);
    saveLayout->addWidget(m_loadButton);
    saveLayout->addWidget(m_deleteButton);
    mainLayout->addWidget(saveGroup);
    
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
    connect(m_deleteButton, &QPushButton::clicked, this, &ControlPanel::deleteSaveClicked);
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
            font-size: 14px;
            font-weight: bold;
            padding: 10px 20px;
            border-radius: 8px;
            border: none;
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
        
        #redoButton {
            background-color: #9c27b0;
            color: white;
        }
        
        #redoButton:hover {
            background-color: #7b1fa2;
        }
        
        #redoButton:pressed {
            background-color: #6a1b9a;
        }
        
        #redoButton:disabled {
            background-color: #ce93d8;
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
        
        #copyrightLabel {
            font-size: 11px;
            color: #95a5a6;
        }
        
        #saveComboBox {
            font-size: 12px;
            padding: 6px 8px;
            border: 1px solid #bdc3c7;
            border-radius: 6px;
            background-color: white;
        }
        
        #saveComboBox:focus {
            border: 2px solid #3498db;
        }
        
        #saveButton, #loadButton, #deleteButton {
            font-size: 12px;
            font-weight: bold;
            padding: 6px 10px;
            border-radius: 6px;
            border: none;
        }
        
        #saveButton {
            background-color: #3498db;
            color: white;
        }
        
        #saveButton:hover {
            background-color: #2980b9;
        }
        
        #saveButton:pressed {
            background-color: #1f6aa5;
        }
        
        #loadButton {
            background-color: #27ae60;
            color: white;
        }
        
        #loadButton:hover {
            background-color: #229954;
        }
        
        #loadButton:pressed {
            background-color: #1e8449;
        }
        
        #deleteButton {
            background-color: #e74c3c;
            color: white;
        }
        
        #deleteButton:hover {
            background-color: #c0392b;
        }
        
        #deleteButton:pressed {
            background-color: #a93226;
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
    m_pvpRadio->setEnabled(true);
    m_pveRadio->setEnabled(true);
}

void ControlPanel::setUndoEnabled(bool enabled)
{
    m_undoButton->setEnabled(enabled);
}

void ControlPanel::setRedoEnabled(bool enabled)
{
    m_redoButton->setEnabled(enabled);
}

void ControlPanel::updateSaveList(const QStringList& saveNames)
{
    QString currentText = m_saveComboBox->currentText();
    m_saveComboBox->clear();
    m_saveComboBox->addItems(saveNames);
    if (!currentText.isEmpty() && saveNames.contains(currentText)) {
        m_saveComboBox->setCurrentText(currentText);
    }
}

QString ControlPanel::getSelectedSave() const
{
    return m_saveComboBox->currentText();
}

} // namespace Gomoku
