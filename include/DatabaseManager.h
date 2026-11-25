
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <string>
#include <sqlite3.h>

class DatabaseManager {
private:
    sqlite3* database;

public:
    // Constructor and Destructor
    DatabaseManager(const std::string& databaseName);
    ~DatabaseManager();

    // Connection
    bool isConnected() const;

    // Database Tables
    bool createTables();

    // Exercise Management
    bool addExercise(
        const std::string& name,
        const std::string& muscleGroup,
        const std::string& equipment,
        int sets,
        int reps,
        double weight
    );

    void viewExercises();

    void searchExercises(const std::string& keyword);

    bool updateExercise(
        int id,
        const std::string& name,
        const std::string& muscleGroup,
        const std::string& equipment,
        int sets,
        int reps,
        double weight
    );

    bool deleteExercise(int id);

    // Exercise Media Management
    bool addMedia(
        int exerciseId,
        const std::string& platform,
        const std::string& mediaType,
        const std::string& url,
        const std::string& description
    );

    void viewMedia(int exerciseId);

    bool updateMedia(
        int mediaId,
        int exerciseId,
        const std::string& platform,
        const std::string& mediaType,
        const std::string& url,
        const std::string& description
    );

    bool deleteMedia(int mediaId);

    // Validation
    bool exerciseExists(int exerciseId);
};

#endif
