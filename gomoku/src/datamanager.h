#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QDir>
#include "types.h"

namespace Gomoku {

class DataManager : public QObject {
    Q_OBJECT

public:
    explicit DataManager(QObject *parent = nullptr);
    
    // 保存游戏统计数据
    bool saveStatistics(const PlayerStatistics& stats);
    
    // 加载游戏统计数据
    PlayerStatistics loadStatistics();
    
    // 保存游戏存档
    bool saveGame(const GameSaveData& saveData);
    
    // 加载游戏存档
    GameSaveData loadGame(const QString& saveName);
    
    // 获取所有存档列表
    QStringList getSaveList();
    
    // 删除存档
    bool deleteSave(const QString& saveName);
    
    // 检查存档是否存在
    bool saveExists(const QString& saveName);

private:
    // 获取数据存储目录路径
    QString getDataDirectory();
    
    // 获取统计数据文件路径
    QString getStatisticsFilePath();
    
    // 获取存档文件路径
    QString getSaveFilePath(const QString& saveName);
    
    // 确保数据目录存在
    void ensureDataDirectoryExists();
    
    // 将Move转换为JSON
    QJsonObject moveToJson(const Move& move);
    
    // 将JSON转换为Move
    Move jsonToMove(const QJsonObject& json);
};

} // namespace Gomoku

#endif // DATAMANAGER_H
