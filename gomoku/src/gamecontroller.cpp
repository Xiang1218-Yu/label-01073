#include "gamecontroller.h"
#include <QTimer>
#include <QDebug>

namespace Gomoku {

GameController::GameController(QObject *parent)
    : QObject(parent)
    , m_logic(new GameLogic(this))
    , m_ai(new AIPlayer(this))
    , m_gameMode(GameMode::PVP)
    , m_gameState(GameState::NotStarted)
    , m_currentPlayer(Player::Black)
    , m_humanPlayer(Player::Black)
{
}

GameController::~GameController()
{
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
            
            checkGameEnd(move.x(), move.y());
            
            if (m_gameState == GameState::Playing) {
                switchPlayer();
            }
        }
    }
}

void GameController::undoMove()
{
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
        emit gameOver(m_gameState);
    } else if (winner == Player::White) {
        m_gameState = GameState::WhiteWin;
        qDebug() << "White wins!";
        emit gameOver(m_gameState);
    } else if (m_logic->isDraw()) {
        m_gameState = GameState::Draw;
        qDebug() << "Draw!";
        emit gameOver(m_gameState);
    }
}

const BoardData& GameController::getBoardData() const
{
    return m_logic->getBoardData();
}

void GameController::redoMove()
{
    if (m_gameState != GameState::Playing) {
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
}

bool GameController::canUndo() const
{
    if (m_gameMode == GameMode::PVE) {
        return m_logic->canUndo() && m_logic->getCurrentHistoryIndex() >= 1;
    }
    return m_logic->canUndo();
}

bool GameController::canRedo() const
{
    if (m_gameMode == GameMode::PVE) {
        return m_logic->canRedo() && m_logic->getCurrentHistoryIndex() < m_logic->getHistory().size() - 2;
    }
    return m_logic->canRedo();
}

const QVector<Move>& GameController::getMoveHistory() const
{
    return m_logic->getHistory();
}

int GameController::getCurrentHistoryIndex() const
{
    return m_logic->getCurrentHistoryIndex();
}

GameSaveData GameController::getSaveData() const
{
    GameSaveData saveData;
    saveData.boardData = getBoardData();
    saveData.moveHistory = getMoveHistory();
    saveData.currentHistoryIndex = getCurrentHistoryIndex();
    saveData.currentPlayer = m_currentPlayer;
    saveData.gameState = m_gameState;
    saveData.gameMode = m_gameMode;
    return saveData;
}

void GameController::restoreFromSave(const GameSaveData& saveData)
{
    m_gameMode = saveData.gameMode;
    m_gameState = saveData.gameState;
    m_currentPlayer = saveData.currentPlayer;
    m_humanPlayer = Player::Black;  // 默认人类玩家执黑
    
    m_logic->reset();
    m_logic->setBoardData(saveData.boardData);
    m_logic->setHistory(saveData.moveHistory, saveData.currentHistoryIndex);
    
    qDebug() << "Game restored from save";
    
    emit gameStarted();
    emit boardUpdated();
    emit currentPlayerChanged(m_currentPlayer);
}

} // namespace Gomoku
