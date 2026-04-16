#include "gamecontroller.h"
#include <QTimer>
#include <QDebug>
#include <QDateTime>

namespace Gomoku {

GameController::GameController(QObject *parent)
    : QObject(parent)
    , m_logic(new GameLogic(this))
    , m_ai(new AIPlayer(this))
    , m_dataManager(new DataManager(this))
    , m_gameMode(GameMode::PVP)
    , m_gameState(GameState::NotStarted)
    , m_currentPlayer(Player::Black)
    , m_humanPlayer(Player::Black)
{
    loadStatistics();
}

GameController::~GameController()
{
    saveStatistics();
}

void GameController::startGame(GameMode mode)
{
    m_gameMode = mode;
    m_gameState = GameState::Playing;
    m_currentPlayer = Player::Black;
    m_humanPlayer = Player::Black;
    
    m_logic->reset();
    
    qDebug() << "Game started, mode:" << (mode == GameMode::PVP ? "PVP" : "PVE");
    
    emit gameStarted();
    emit boardUpdated();
    emit currentPlayerChanged(m_currentPlayer);
    emit undoRedoStateChanged();
}

void GameController::makeMove(int row, int col)
{
    if (m_gameState != GameState::Playing) {
        qDebug() << "Game not in playing state";
        return;
    }
    
    // PVE 模式下，只有人类玩家回合才能落子
    if (m_gameMode == GameMode::PVE && m_currentPlayer != m_humanPlayer) {
        qDebug() << "Not human player's turn";
        return;
    }
    
    if (!m_logic->placePiece(row, col, m_currentPlayer)) {
        qDebug() << "Invalid move at" << row << col;
        return;
    }
    
    qDebug() << "Move placed at" << row << col << "by" << playerName(m_currentPlayer);
    
    emit boardUpdated();
    emit undoRedoStateChanged();
    
    // 检查游戏结束
    checkGameEnd(row, col);
    
    if (m_gameState == GameState::Playing) {
        switchPlayer();
        
        // PVE 模式下，AI 自动落子
        if (m_gameMode == GameMode::PVE && m_currentPlayer != m_humanPlayer) {
            QTimer::singleShot(300, this, &GameController::aiMove);
        }
    }
}

void GameController::aiMove()
{
    if (m_gameState != GameState::Playing) {
        return;
    }
    
    QPoint move = m_ai->calculateMove(m_logic->getBoardData(), m_currentPlayer);
    
    if (move.x() >= 0 && move.y() >= 0) {
        if (m_logic->placePiece(move.x(), move.y(), m_currentPlayer)) {
            qDebug() << "AI move at" << move.x() << move.y();
            
            emit boardUpdated();
            emit undoRedoStateChanged();
            
            checkGameEnd(move.x(), move.y());
            
            if (m_gameState == GameState::Playing) {
                switchPlayer();
            }
        }
    }
}

bool GameController::canUndo() const
{
    if (m_gameMode == GameMode::PVE) {
        // PVE模式需要至少两步才能撤销（玩家和AI各一步）
        return m_logic->getHistoryIndex() >= 1;
    } else {
        return m_logic->canUndo();
    }
}

bool GameController::canRedo() const
{
    if (m_gameMode == GameMode::PVE) {
        // PVE模式需要至少两步才能重做（玩家和AI各一步）
        return m_logic->getHistoryIndex() < m_logic->getHistory().size() - 2;
    } else {
        return m_logic->canRedo();
    }
}

void GameController::undoMove()
{
    if (!canUndo()) {
        return;
    }
    
    if (m_gameState != GameState::Playing && m_gameState != GameState::NotStarted) {
        // 游戏已结束，允许悔棋继续
        m_gameState = GameState::Playing;
    }
    
    if (m_gameMode == GameMode::PVE) {
        // PVE 模式悔两步（玩家和 AI 各一步）
        if (m_logic->undoMove()) {
            m_logic->undoMove();
            m_currentPlayer = m_humanPlayer;
        }
    } else {
        // PVP 模式悔一步
        if (m_logic->undoMove()) {
            switchPlayer();
        }
    }
    
    qDebug() << "Undo move, current player:" << playerName(m_currentPlayer);
    
    emit boardUpdated();
    emit currentPlayerChanged(m_currentPlayer);
    emit undoRedoStateChanged();
}

void GameController::redoMove()
{
    if (!canRedo()) {
        return;
    }
    
    if (m_gameMode == GameMode::PVE) {
        // PVE 模式重做两步（玩家和 AI 各一步）
        if (m_logic->redoMove()) {
            m_logic->redoMove();
            m_currentPlayer = m_humanPlayer;
        }
    } else {
        // PVP 模式重做一步
        if (m_logic->redoMove()) {
            switchPlayer();
        }
    }
    
    qDebug() << "Redo move, current player:" << playerName(m_currentPlayer);
    
    emit boardUpdated();
    emit currentPlayerChanged(m_currentPlayer);
    emit undoRedoStateChanged();
}

bool GameController::saveGame(const QString& saveName)
{
    GameSaveData saveData;
    saveData.saveName = saveName;
    saveData.saveTime = QDateTime::currentDateTime();
    saveData.gameMode = m_gameMode;
    saveData.gameState = m_gameState;
    saveData.currentPlayer = m_currentPlayer;
    saveData.humanPlayer = m_humanPlayer;
    saveData.moveHistory = m_logic->getHistory();
    saveData.historyIndex = m_logic->getHistoryIndex();
    
    bool success = m_dataManager->saveGame(saveData);
    qDebug() << "Save game" << saveName << (success ? "success" : "failed");
    return success;
}

bool GameController::loadGame(const QString& saveName)
{
    GameSaveData saveData = m_dataManager->loadGame(saveName);
    if (saveData.saveName.isEmpty()) {
        qDebug() << "Load game failed: save not found";
        return false;
    }
    
    m_gameMode = saveData.gameMode;
    m_gameState = saveData.gameState;
    m_currentPlayer = saveData.currentPlayer;
    m_humanPlayer = saveData.humanPlayer;
    m_logic->restoreFromHistory(saveData.moveHistory, saveData.historyIndex);
    
    qDebug() << "Load game" << saveName << "success";
    
    emit gameStarted();
    emit boardUpdated();
    emit currentPlayerChanged(m_currentPlayer);
    emit undoRedoStateChanged();
    
    return true;
}

QStringList GameController::getSaveList()
{
    return m_dataManager->getSaveList();
}

bool GameController::deleteSave(const QString& saveName)
{
    return m_dataManager->deleteSave(saveName);
}

void GameController::switchPlayer()
{
    m_currentPlayer = getOpponent(m_currentPlayer);
    emit currentPlayerChanged(m_currentPlayer);
}

void GameController::checkGameEnd(int row, int col)
{
    Player winner = m_logic->checkWin(row, col);
    
    if (winner == Player::Black) {
        m_gameState = GameState::BlackWin;
        qDebug() << "Black wins!";
        updateStatistics(GameState::BlackWin);
        emit gameOver(m_gameState);
    } else if (winner == Player::White) {
        m_gameState = GameState::WhiteWin;
        qDebug() << "White wins!";
        updateStatistics(GameState::WhiteWin);
        emit gameOver(m_gameState);
    } else if (m_logic->isDraw()) {
        m_gameState = GameState::Draw;
        qDebug() << "Draw!";
        updateStatistics(GameState::Draw);
        emit gameOver(m_gameState);
    }
}

void GameController::updateStatistics(GameState result)
{
    m_statistics.totalGames++;
    
    if (m_gameMode == GameMode::PVP) {
        m_statistics.pvpGames++;
    } else {
        m_statistics.pveGames++;
    }
    
    switch (result) {
        case GameState::BlackWin:
            m_statistics.blackWins++;
            break;
        case GameState::WhiteWin:
            m_statistics.whiteWins++;
            break;
        case GameState::Draw:
            m_statistics.draws++;
            break;
        default:
            break;
    }
    
    saveStatistics();
    emit statisticsUpdated();
}

void GameController::saveStatistics()
{
    m_dataManager->saveStatistics(m_statistics);
}

void GameController::loadStatistics()
{
    m_statistics = m_dataManager->loadStatistics();
    emit statisticsUpdated();
}

const BoardData& GameController::getBoardData() const
{
    return m_logic->getBoardData();
}

void GameController::resetStatistics()
{
    m_statistics = PlayerStatistics();
    saveStatistics();
    emit statisticsUpdated();
    qDebug() << "Statistics reset";
}

} // namespace Gomoku
