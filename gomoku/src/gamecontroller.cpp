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
    // 启动时加载玩家统计数据
    loadPlayerStats();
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
    
    // 记录落子到历史，清空重做栈
    m_moveHistory.append(Move(row, col, m_currentPlayer));
    m_redoStack.clear();
    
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
            // 记录AI落子到历史，清空重做栈
            m_moveHistory.append(Move(move.x(), move.y(), m_currentPlayer));
            m_redoStack.clear();
            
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
        if (m_moveHistory.size() >= 2) {
            // 撤销AI的一步
            Move aiMove = m_moveHistory.takeLast();
            m_redoStack.push(aiMove);
            m_logic->undoMove();
            
            // 撤销玩家的一步
            Move playerMove = m_moveHistory.takeLast();
            m_redoStack.push(playerMove);
            m_logic->undoMove();
            
            m_currentPlayer = m_humanPlayer;
        }
    } else {
        // PVP 模式悔一步
        if (!m_moveHistory.isEmpty()) {
            Move lastMove = m_moveHistory.takeLast();
            m_redoStack.push(lastMove);
            m_logic->undoMove();
            switchPlayer();
        }
    }
    
    qDebug() << "Undo move, current player:" << playerName(m_currentPlayer);
    
    emit boardUpdated();
    emit currentPlayerChanged(m_currentPlayer);
}

void GameController::redoMove()
{
    if (m_redoStack.isEmpty()) {
        return;
    }
    
    if (m_gameMode == GameMode::PVE) {
        // PVE 模式重做两步（玩家和 AI 各一步）
        if (m_redoStack.size() >= 2) {
            // 重做玩家的一步
            Move playerMove = m_redoStack.pop();
            m_logic->placePiece(playerMove.row, playerMove.col, playerMove.player);
            m_moveHistory.append(playerMove);
            
            // 重做AI的一步
            Move aiMove = m_redoStack.pop();
            m_logic->placePiece(aiMove.row, aiMove.col, aiMove.player);
            m_moveHistory.append(aiMove);
            
            m_currentPlayer = m_humanPlayer;
        }
    } else {
        // PVP 模式重做一步
        Move redoMove = m_redoStack.pop();
        m_logic->placePiece(redoMove.row, redoMove.col, redoMove.player);
        m_moveHistory.append(redoMove);
        switchPlayer();
    }
    
    qDebug() << "Redo move, current player:" << playerName(m_currentPlayer);
    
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
        updatePlayerStats(m_gameState);
        qDebug() << "Black wins!";
        emit gameOver(m_gameState);
    } else if (winner == Player::White) {
        m_gameState = GameState::WhiteWin;
        updatePlayerStats(m_gameState);
        qDebug() << "White wins!";
        emit gameOver(m_gameState);
    } else if (m_logic->isDraw()) {
        m_gameState = GameState::Draw;
        updatePlayerStats(m_gameState);
        qDebug() << "Draw!";
        emit gameOver(m_gameState);
    }
}

const BoardData& GameController::getBoardData() const
{
    return m_logic->getBoardData();
}

const PlayerStats& GameController::getPlayerStats(Player player) const
{
    if (player == Player::Black) {
        return m_blackStats;
    } else {
        return m_whiteStats;
    }
}

void GameController::saveGame() const
{
    QSettings settings("GomokuGame", "Gomoku");
    
    // 保存游戏基本信息
    settings.setValue("gameMode", static_cast<int>(m_gameMode));
    settings.setValue("currentPlayer", static_cast<int>(m_currentPlayer));
    settings.setValue("gameState", static_cast<int>(m_gameState));
    
    // 保存落子历史
    settings.beginWriteArray("moveHistory");
    for (int i = 0; i < m_moveHistory.size(); ++i) {
        settings.setArrayIndex(i);
        settings.setValue("row", m_moveHistory[i].row);
        settings.setValue("col", m_moveHistory[i].col);
        settings.setValue("player", static_cast<int>(m_moveHistory[i].player));
    }
    settings.endArray();
}

bool GameController::loadGame()
{
    QSettings settings("GomokuGame", "Gomoku");
    
    if (!settings.contains("gameMode")) {
        return false;
    }
    
    // 读取游戏基本信息
    m_gameMode = static_cast<GameMode>(settings.value("gameMode").toInt());
    m_currentPlayer = static_cast<Player>(settings.value("currentPlayer").toInt());
    m_gameState = static_cast<GameState>(settings.value("gameState").toInt());
    
    // 读取落子历史
    int moveCount = settings.beginReadArray("moveHistory");
    m_moveHistory.clear();
    m_redoStack.clear();
    m_logic->reset();
    
    for (int i = 0; i < moveCount; ++i) {
        settings.setArrayIndex(i);
        int row = settings.value("row").toInt();
        int col = settings.value("col").toInt();
        Player player = static_cast<Player>(settings.value("player").toInt());
        
        m_logic->placePiece(row, col, player);
        m_moveHistory.append(Move(row, col, player));
    }
    settings.endArray();
    
    emit boardUpdated();
    emit currentPlayerChanged(m_currentPlayer);
    
    return true;
}

void GameController::savePlayerStats() const
{
    QSettings settings("GomokuGame", "Gomoku");
    
    // 保存黑棋统计
    settings.beginGroup("BlackStats");
    settings.setValue("totalGames", m_blackStats.totalGames);
    settings.setValue("winCount", m_blackStats.winCount);
    settings.setValue("loseCount", m_blackStats.loseCount);
    settings.setValue("drawCount", m_blackStats.drawCount);
    settings.setValue("maxWinStreak", m_blackStats.maxWinStreak);
    settings.setValue("currentWinStreak", m_blackStats.currentWinStreak);
    settings.endGroup();
    
    // 保存白棋统计
    settings.beginGroup("WhiteStats");
    settings.setValue("totalGames", m_whiteStats.totalGames);
    settings.setValue("winCount", m_whiteStats.winCount);
    settings.setValue("loseCount", m_whiteStats.loseCount);
    settings.setValue("drawCount", m_whiteStats.drawCount);
    settings.setValue("maxWinStreak", m_whiteStats.maxWinStreak);
    settings.setValue("currentWinStreak", m_whiteStats.currentWinStreak);
    settings.endGroup();
}

void GameController::loadPlayerStats()
{
    QSettings settings("GomokuGame", "Gomoku");
    
    // 加载黑棋统计
    settings.beginGroup("BlackStats");
    m_blackStats.totalGames = settings.value("totalGames", 0).toInt();
    m_blackStats.winCount = settings.value("winCount", 0).toInt();
    m_blackStats.loseCount = settings.value("loseCount", 0).toInt();
    m_blackStats.drawCount = settings.value("drawCount", 0).toInt();
    m_blackStats.maxWinStreak = settings.value("maxWinStreak", 0).toInt();
    m_blackStats.currentWinStreak = settings.value("currentWinStreak", 0).toInt();
    settings.endGroup();
    
    // 加载白棋统计
    settings.beginGroup("WhiteStats");
    m_whiteStats.totalGames = settings.value("totalGames", 0).toInt();
    m_whiteStats.winCount = settings.value("winCount", 0).toInt();
    m_whiteStats.loseCount = settings.value("loseCount", 0).toInt();
    m_whiteStats.drawCount = settings.value("drawCount", 0).toInt();
    m_whiteStats.maxWinStreak = settings.value("maxWinStreak", 0).toInt();
    m_whiteStats.currentWinStreak = settings.value("currentWinStreak", 0).toInt();
    settings.endGroup();
}

void GameController::updatePlayerStats(GameState result)
{
    if (result == GameState::BlackWin) {
        // 黑棋胜利
        m_blackStats.totalGames++;
        m_blackStats.winCount++;
        m_blackStats.currentWinStreak++;
        m_blackStats.maxWinStreak = qMax(m_blackStats.maxWinStreak, m_blackStats.currentWinStreak);
        
        m_whiteStats.totalGames++;
        m_whiteStats.loseCount++;
        m_whiteStats.currentWinStreak = 0;
    } else if (result == GameState::WhiteWin) {
        // 白棋胜利
        m_whiteStats.totalGames++;
        m_whiteStats.winCount++;
        m_whiteStats.currentWinStreak++;
        m_whiteStats.maxWinStreak = qMax(m_whiteStats.maxWinStreak, m_whiteStats.currentWinStreak);
        
        m_blackStats.totalGames++;
        m_blackStats.loseCount++;
        m_blackStats.currentWinStreak = 0;
    } else if (result == GameState::Draw) {
        // 平局
        m_blackStats.totalGames++;
        m_blackStats.drawCount++;
        m_blackStats.currentWinStreak = 0;
        
        m_whiteStats.totalGames++;
        m_whiteStats.drawCount++;
        m_whiteStats.currentWinStreak = 0;
    }
    
    savePlayerStats();
}

} // namespace Gomoku
