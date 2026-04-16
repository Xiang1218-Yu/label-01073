#include "gamepersistence.h"
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>
#include <QDateTime>

namespace Gomoku {

GamePersistence::GamePersistence(QObject *parent)
    : QObject(parent)
{
    ensureDataDirectory();
    loadPlayerStats(m_currentStats);
}

void GamePersistence::ensureDataDirectory() const
{
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(dataPath);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
}

QString GamePersistence::getSaveFilePath(const QString& slotName) const
{
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QString("%1/%2.json").arg(dataPath, slotName);
}

QString GamePersistence::getStatsFilePath() const
{
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QString("%1/player_stats.json").arg(dataPath);
}

QJsonObject GamePersistence::boardDataToJson(const BoardData& board) const
{
    QJsonObject json;
    QJsonArray rows;
    
    for (const auto& row : board) {
        QJsonArray cols;
        for (Player cell : row) {
            cols.append(static_cast<int>(cell));
        }
        rows.append(cols);
    }
    
    json["rows"] = rows;
    return json;
}

BoardData GamePersistence::jsonToBoardData(const QJsonObject& json) const
{
    BoardData board(BOARD_SIZE, QVector<Player>(BOARD_SIZE, Player::None));
    
    if (json.contains("rows")) {
        QJsonArray rows = json["rows"].toArray();
        for (int i = 0; i < rows.size() && i < BOARD_SIZE; ++i) {
            QJsonArray cols = rows[i].toArray();
            for (int j = 0; j < cols.size() && j < BOARD_SIZE; ++j) {
                board[i][j] = static_cast<Player>(cols[j].toInt());
            }
        }
    }
    
    return board;
}

QJsonArray GamePersistence::historyToJson(const QVector<Move>& history) const
{
    QJsonArray array;
    for (const Move& move : history) {
        QJsonObject obj;
        obj["row"] = move.row;
        obj["col"] = move.col;
        obj["player"] = static_cast<int>(move.player);
        array.append(obj);
    }
    return array;
}

QVector<Move> GamePersistence::jsonToHistory(const QJsonArray& json) const
{
    QVector<Move> history;
    for (const auto& item : json) {
        QJsonObject obj = item.toObject();
        Move move;
        move.row = obj["row"].toInt();
        move.col = obj["col"].toInt();
        move.player = static_cast<Player>(obj["player"].toInt());
        history.append(move);
    }
    return history;
}

bool GamePersistence::saveGame(const GameSaveData& saveData, const QString& slotName)
{
    QJsonObject root;
    
    root["board"] = boardDataToJson(saveData.boardData);
    root["history"] = historyToJson(saveData.moveHistory);
    root["currentHistoryIndex"] = saveData.currentHistoryIndex;
    root["currentPlayer"] = static_cast<int>(saveData.currentPlayer);
    root["gameState"] = static_cast<int>(saveData.gameState);
    root["gameMode"] = static_cast<int>(saveData.gameMode);
    root["saveTime"] = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    
    QJsonDocument doc(root);
    QFile file(getSaveFilePath(slotName));
    
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    file.write(doc.toJson());
    file.close();
    return true;
}

bool GamePersistence::loadGame(GameSaveData& saveData, const QString& slotName)
{
    QFile file(getSaveFilePath(slotName));
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return false;
    }
    
    QJsonObject root = doc.object();
    
    saveData.boardData = jsonToBoardData(root["board"].toObject());
    saveData.moveHistory = jsonToHistory(root["history"].toArray());
    saveData.currentHistoryIndex = root["currentHistoryIndex"].toInt(-1);
    saveData.currentPlayer = static_cast<Player>(root["currentPlayer"].toInt(0));
    saveData.gameState = static_cast<GameState>(root["gameState"].toInt(0));
    saveData.gameMode = static_cast<GameMode>(root["gameMode"].toInt(0));
    saveData.saveTime = root["saveTime"].toString();
    
    return true;
}

bool GamePersistence::deleteSave(const QString& slotName)
{
    QFile file(getSaveFilePath(slotName));
    return file.remove();
}

bool GamePersistence::hasSave(const QString& slotName) const
{
    QFile file(getSaveFilePath(slotName));
    return file.exists();
}

QStringList GamePersistence::getSaveList() const
{
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(dataPath);
    QStringList filters;
    filters << "*.json";
    QStringList files = dir.entryList(filters, QDir::Files);
    
    QStringList saveList;
    for (const QString& file : files) {
        if (file != "player_stats.json") {
            saveList.append(file.left(file.length() - 5));  // 移除 .json 后缀
        }
    }
    
    return saveList;
}

bool GamePersistence::savePlayerStats(const PlayerStats& stats)
{
    QJsonObject root;
    root["blackWins"] = stats.blackWins;
    root["whiteWins"] = stats.whiteWins;
    root["draws"] = stats.draws;
    root["totalGames"] = stats.totalGames;
    
    QJsonDocument doc(root);
    QFile file(getStatsFilePath());
    
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    file.write(doc.toJson());
    file.close();
    return true;
}

bool GamePersistence::loadPlayerStats(PlayerStats& stats)
{
    QFile file(getStatsFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        stats = PlayerStats();
        return false;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        stats = PlayerStats();
        return false;
    }
    
    QJsonObject root = doc.object();
    stats.blackWins = root["blackWins"].toInt(0);
    stats.whiteWins = root["whiteWins"].toInt(0);
    stats.draws = root["draws"].toInt(0);
    stats.totalGames = root["totalGames"].toInt(0);
    
    return true;
}

void GamePersistence::updateStats(GameState result)
{
    switch (result) {
        case GameState::BlackWin:
            m_currentStats.blackWins++;
            break;
        case GameState::WhiteWin:
            m_currentStats.whiteWins++;
            break;
        case GameState::Draw:
            m_currentStats.draws++;
            break;
        default:
            return;
    }
    
    m_currentStats.totalGames++;
    savePlayerStats(m_currentStats);
}

} // namespace Gomoku
