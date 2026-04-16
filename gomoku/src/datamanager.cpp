#include "datamanager.h"
#include <QStandardPaths>
#include <QDebug>

namespace Gomoku {

DataManager::DataManager(QObject *parent)
    : QObject(parent)
{
    ensureDataDirectoryExists();
}

QString DataManager::getDataDirectory()
{
    QString appDataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return appDataPath + "/GomokuData";
}

QString DataManager::getStatisticsFilePath()
{
    return getDataDirectory() + "/statistics.json";
}

QString DataManager::getSaveFilePath(const QString& saveName)
{
    return getDataDirectory() + "/saves/" + saveName + ".json";
}

void DataManager::ensureDataDirectoryExists()
{
    QDir dir(getDataDirectory());
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    
    // 创建saves子目录
    QDir savesDir(getDataDirectory() + "/saves");
    if (!savesDir.exists()) {
        savesDir.mkpath(".");
    }
}

QJsonObject DataManager::moveToJson(const Move& move)
{
    QJsonObject json;
    json["row"] = move.row;
    json["col"] = move.col;
    json["player"] = static_cast<int>(move.player);
    return json;
}

Move DataManager::jsonToMove(const QJsonObject& json)
{
    Move move;
    move.row = json["row"].toInt(-1);
    move.col = json["col"].toInt(-1);
    move.player = static_cast<Player>(json["player"].toInt(0));
    return move;
}

bool DataManager::saveStatistics(const PlayerStatistics& stats)
{
    QJsonObject json;
    json["totalGames"] = stats.totalGames;
    json["blackWins"] = stats.blackWins;
    json["whiteWins"] = stats.whiteWins;
    json["draws"] = stats.draws;
    json["pvpGames"] = stats.pvpGames;
    json["pveGames"] = stats.pveGames;
    
    QJsonDocument doc(json);
    QFile file(getStatisticsFilePath());
    
    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "Failed to open statistics file for writing";
        return false;
    }
    
    file.write(doc.toJson());
    file.close();
    return true;
}

PlayerStatistics DataManager::loadStatistics()
{
    PlayerStatistics stats;
    QFile file(getStatisticsFilePath());
    
    if (!file.exists()) {
        return stats;
    }
    
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Failed to open statistics file for reading";
        return stats;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return stats;
    }
    
    QJsonObject json = doc.object();
    stats.totalGames = json["totalGames"].toInt(0);
    stats.blackWins = json["blackWins"].toInt(0);
    stats.whiteWins = json["whiteWins"].toInt(0);
    stats.draws = json["draws"].toInt(0);
    stats.pvpGames = json["pvpGames"].toInt(0);
    stats.pveGames = json["pveGames"].toInt(0);
    
    return stats;
}

bool DataManager::saveGame(const GameSaveData& saveData)
{
    QJsonObject json;
    json["saveName"] = saveData.saveName;
    json["saveTime"] = saveData.saveTime.toString(Qt::ISODate);
    json["gameMode"] = static_cast<int>(saveData.gameMode);
    json["gameState"] = static_cast<int>(saveData.gameState);
    json["currentPlayer"] = static_cast<int>(saveData.currentPlayer);
    json["humanPlayer"] = static_cast<int>(saveData.humanPlayer);
    json["historyIndex"] = saveData.historyIndex;
    
    QJsonArray historyArray;
    for (const Move& move : saveData.moveHistory) {
        historyArray.append(moveToJson(move));
    }
    json["moveHistory"] = historyArray;
    
    QJsonDocument doc(json);
    QFile file(getSaveFilePath(saveData.saveName));
    
    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "Failed to open save file for writing:" << saveData.saveName;
        return false;
    }
    
    file.write(doc.toJson());
    file.close();
    return true;
}

GameSaveData DataManager::loadGame(const QString& saveName)
{
    GameSaveData saveData;
    QFile file(getSaveFilePath(saveName));
    
    if (!file.exists()) {
        return saveData;
    }
    
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Failed to open save file for reading:" << saveName;
        return saveData;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return saveData;
    }
    
    QJsonObject json = doc.object();
    saveData.saveName = json["saveName"].toString();
    saveData.saveTime = QDateTime::fromString(json["saveTime"].toString(), Qt::ISODate);
    saveData.gameMode = static_cast<GameMode>(json["gameMode"].toInt(0));
    saveData.gameState = static_cast<GameState>(json["gameState"].toInt(0));
    saveData.currentPlayer = static_cast<Player>(json["currentPlayer"].toInt(0));
    saveData.humanPlayer = static_cast<Player>(json["humanPlayer"].toInt(0));
    saveData.historyIndex = json["historyIndex"].toInt(-1);
    
    QJsonArray historyArray = json["moveHistory"].toArray();
    for (const QJsonValue& value : historyArray) {
        if (value.isObject()) {
            saveData.moveHistory.append(jsonToMove(value.toObject()));
        }
    }
    
    return saveData;
}

QStringList DataManager::getSaveList()
{
    QDir savesDir(getDataDirectory() + "/saves");
    QStringList filters;
    filters << "*.json";
    savesDir.setNameFilters(filters);
    
    QStringList saveFiles = savesDir.entryList(QDir::Files);
    QStringList saveNames;
    
    for (const QString& file : saveFiles) {
        saveNames.append(file.left(file.length() - 5)); // 移除 .json 后缀
    }
    
    return saveNames;
}

bool DataManager::deleteSave(const QString& saveName)
{
    QFile file(getSaveFilePath(saveName));
    if (file.exists()) {
        return file.remove();
    }
    return false;
}

bool DataManager::saveExists(const QString& saveName)
{
    QFile file(getSaveFilePath(saveName));
    return file.exists();
}

} // namespace Gomoku
