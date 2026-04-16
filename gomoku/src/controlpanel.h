#ifndef CONTROLPANEL_H
#define CONTROLPANEL_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QRadioButton>
#include <QButtonGroup>
#include <QComboBox>
#include "types.h"

namespace Gomoku {

class ControlPanel : public QWidget {
    Q_OBJECT

public:
    explicit ControlPanel(QWidget *parent = nullptr);
    
    // 更新当前玩家显示
    void setCurrentPlayer(Player player);
    
    // 更新游戏状态显示
    void setGameState(GameState state);
    
    // 获取选择的游戏模式
    GameMode getSelectedMode() const;
    
    // 设置按钮状态
    void setGameStarted(bool started);
    
    // 游戏结束，允许切换模式
    void setGameEnded();
    
    // 设置撤销/重做按钮状态
    void setUndoEnabled(bool enabled);
    void setRedoEnabled(bool enabled);
    
    // 更新存档列表
    void updateSaveList(const QStringList& saveNames);
    
    // 获取当前选中的存档名称
    QString getSelectedSave() const;

signals:
    void startGameClicked();
    void undoClicked();
    void redoClicked();
    void saveGameClicked();
    void loadGameClicked();
    void deleteSaveClicked();
    void restartClicked();

private:
    void setupUI();
    void setupStyles();
    
    QLabel* m_titleLabel;
    QLabel* m_statusLabel;
    QLabel* m_currentPlayerLabel;
    QLabel* m_playerIndicator;
    
    QRadioButton* m_pvpRadio;
    QRadioButton* m_pveRadio;
    QButtonGroup* m_modeGroup;
    
    QPushButton* m_startButton;
    QPushButton* m_undoButton;
    QPushButton* m_redoButton;
    QPushButton* m_restartButton;
    
    // 存档相关控件
    QComboBox* m_saveComboBox;
    QPushButton* m_saveButton;
    QPushButton* m_loadButton;
    QPushButton* m_deleteButton;
};

} // namespace Gomoku

#endif // CONTROLPANEL_H
