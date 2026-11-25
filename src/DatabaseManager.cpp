
#include "DatabaseManager.h"
#include <iostream>

// ==========================================
// CONSTRUCTOR
// ==========================================

DatabaseManager::DatabaseManager(const std::string& databaseName)
    : database(nullptr) {

    int result = sqlite3_open(databaseName.c_str(), &database);

    if (result != SQLITE_OK) {
        std::cerr << "Database connection failed: "
                  << sqlite3_errmsg(database) << '\n';
    }
    else {
        std::cout << "Database connected successfully!\n";

        // Enable foreign-key support
        char* errorMessage = nullptr;

        int foreignKeyResult = sqlite3_exec(
            database,
            "PRAGMA foreign_keys = ON;",
            nullptr,
            nullptr,
            &errorMessage
        );

        if (foreignKeyResult != SQLITE_OK) {
            std::cerr << "Foreign key activation failed: "
                      << (errorMessage ? errorMessage : "Unknown error")
                      << '\n';

            sqlite3_free(errorMessage);
        }
    }
}

// ==========================================
// DESTRUCTOR
// ==========================================

DatabaseManager::~DatabaseManager() {
    if (database != nullptr) {
        sqlite3_close(database);
    }
}

// ==========================================
// CONNECTION STATUS
// ==========================================

bool DatabaseManager::isConnected() const {
    return database != nullptr;
}

// ==========================================
// CREATE DATABASE TABLES
// ==========================================

bool DatabaseManager::createTables() {

    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS Exercises (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            muscle_group TEXT NOT NULL,
            equipment TEXT,
            sets INTEGER,
            reps INTEGER,
            weight REAL
        );

        CREATE TABLE IF NOT EXISTS ExerciseMedia (
            media_id INTEGER PRIMARY KEY AUTOINCREMENT,
            exercise_id INTEGER NOT NULL,
            platform TEXT NOT NULL,
            media_type TEXT NOT NULL,
            url TEXT NOT NULL,
            description TEXT,
            FOREIGN KEY (exercise_id)
                REFERENCES Exercises(id)
                ON DELETE CASCADE
        );
    )";

    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        database,
        sql,
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK) {
        std::cerr << "Table creation failed: "
                  << errorMessage << '\n';

        sqlite3_free(errorMessage);
        return false;
    }

    std::cout << "Database tables created successfully!\n";

    return true;
}

// ==========================================
// ADD EXERCISE
// ==========================================

bool DatabaseManager::addExercise(
    const std::string& name,
    const std::string& muscleGroup,
    const std::string& equipment,
    int sets,
    int reps,
    double weight
) {

    const char* sql =
        "INSERT INTO Exercises "
        "(name, muscle_group, equipment, sets, reps, weight) "
        "VALUES (?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(
        database,
        sql,
        -1,
        &statement,
        nullptr
    ) != SQLITE_OK) {

        std::cerr << "Prepare failed: "
                  << sqlite3_errmsg(database) << '\n';

        return false;
    }

    sqlite3_bind_text(statement, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(statement, 2, muscleGroup.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(statement, 3, equipment.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(statement, 4, sets);
    sqlite3_bind_int(statement, 5, reps);
    sqlite3_bind_double(statement, 6, weight);

    bool success = sqlite3_step(statement) == SQLITE_DONE;

    if (success) {
        std::cout << "Exercise saved successfully!\n";

        std::cout << "New Exercise ID: "
                  << sqlite3_last_insert_rowid(database) << '\n';
    }
    else {
        std::cerr << "Insert failed: "
                  << sqlite3_errmsg(database) << '\n';
    }

    sqlite3_finalize(statement);

    return success;
}

// ==========================================
// VIEW ALL EXERCISES
// ==========================================

void DatabaseManager::viewExercises() {

    const char* sql = "SELECT * FROM Exercises;";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(
        database,
        sql,
        -1,
        &statement,
        nullptr
    ) != SQLITE_OK) {

        std::cerr << "Read failed: "
                  << sqlite3_errmsg(database) << '\n';

        return;
    }

    std::cout << "\n========== SAVED EXERCISES ==========\n";

    int count = 0;

    while (sqlite3_step(statement) == SQLITE_ROW) {

        count++;

        int id = sqlite3_column_int(statement, 0);

        const char* name =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 1));

        const char* muscle =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 2));

        const char* equipment =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 3));

        int sets = sqlite3_column_int(statement, 4);
        int reps = sqlite3_column_int(statement, 5);

        double weight = sqlite3_column_double(statement, 6);

        std::cout << "\nExercise ID: " << id << '\n';
        std::cout << "Name: " << (name ? name : "") << '\n';
        std::cout << "Muscle: " << (muscle ? muscle : "") << '\n';
        std::cout << "Equipment: " << (equipment ? equipment : "") << '\n';
        std::cout << "Sets: " << sets << '\n';
        std::cout << "Reps: " << reps << '\n';
        std::cout << "Weight: " << weight << " kg\n";

        std::cout << "------------------------------------\n";
    }

    std::cout << "\nTotal Exercises: " << count << '\n';

    sqlite3_finalize(statement);
}

// ==========================================
// SEARCH EXERCISES
// ==========================================

void DatabaseManager::searchExercises(const std::string& keyword) {

    const char* sql =
        "SELECT * FROM Exercises "
        "WHERE name LIKE ? "
        "OR muscle_group LIKE ? "
        "OR equipment LIKE ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(
        database,
        sql,
        -1,
        &stmt,
        nullptr
    ) != SQLITE_OK) {

        std::cout << "Search query failed: "
                  << sqlite3_errmsg(database) << '\n';

        return;
    }

    std::string searchTerm = "%" + keyword + "%";

    sqlite3_bind_text(stmt, 1, searchTerm.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, searchTerm.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, searchTerm.c_str(), -1, SQLITE_TRANSIENT);

    bool found = false;

    std::cout << "\n--- SEARCH RESULTS ---\n";

    while (sqlite3_step(stmt) == SQLITE_ROW) {

        found = true;

        std::cout << "\nID: " << sqlite3_column_int(stmt, 0);

        std::cout << "\nName: "
                  << reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));

        std::cout << "\nMuscle Group: "
                  << reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));

        std::cout << "\nEquipment: "
                  << reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        std::cout << "\nSets: " << sqlite3_column_int(stmt, 4);
        std::cout << "\nReps: " << sqlite3_column_int(stmt, 5);

        std::cout << "\nWeight: "
                  << sqlite3_column_double(stmt, 6) << " kg\n";
    }

    if (!found) {
        std::cout << "No matching exercises found.\n";
    }

    sqlite3_finalize(stmt);
}

// ==========================================
// UPDATE EXERCISE
// ==========================================

bool DatabaseManager::updateExercise(
    int id,
    const std::string& name,
    const std::string& muscleGroup,
    const std::string& equipment,
    int sets,
    int reps,
    double weight
) {

    const char* sql =
        "UPDATE Exercises SET "
        "name = ?, "
        "muscle_group = ?, "
        "equipment = ?, "
        "sets = ?, "
        "reps = ?, "
        "weight = ? "
        "WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(
        database,
        sql,
        -1,
        &stmt,
        nullptr
    ) != SQLITE_OK) {

        std::cout << "Update query failed: "
                  << sqlite3_errmsg(database) << '\n';

        return false;
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, muscleGroup.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, equipment.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 4, sets);
    sqlite3_bind_int(stmt, 5, reps);
    sqlite3_bind_double(stmt, 6, weight);
    sqlite3_bind_int(stmt, 7, id);

    bool success = sqlite3_step(stmt) == SQLITE_DONE;

    if (success && sqlite3_changes(database) > 0) {
        std::cout << "Exercise updated successfully!\n";
    }
    else if (success) {
        std::cout << "No exercise found with ID: " << id << '\n';
        success = false;
    }
    else {
        std::cout << "Failed to update exercise: "
                  << sqlite3_errmsg(database) << '\n';

        success = false;
    }

    sqlite3_finalize(stmt);

    return success;
}


// ==========================================
// UPDATE EXERCISE MEDIA
// ==========================================

bool DatabaseManager::updateMedia(
    int mediaId,
    int exerciseId,
    const std::string& platform,
    const std::string& mediaType,
    const std::string& url,
    const std::string& description
) {
    const char* sql =
        "UPDATE ExerciseMedia SET "
        "platform = ?, "
        "media_type = ?, "
        "url = ?, "
        "description = ? "
        "WHERE media_id = ? AND exercise_id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(database, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Update media query failed: "
                  << sqlite3_errmsg(database) << '\n';
        return false;
    }

    sqlite3_bind_text(stmt, 1, platform.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, mediaType.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, url.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, description.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, mediaId);
    sqlite3_bind_int(stmt, 6, exerciseId);

    bool success = sqlite3_step(stmt) == SQLITE_DONE;

    if (success && sqlite3_changes(database) > 0) {
        std::cout << "Media updated successfully!\n";
    }
    else if (success) {
        std::cout << "Media ID not found for this exercise.\n";
        success = false;
    }
    else {
        std::cout << "Failed to update media: "
                  << sqlite3_errmsg(database) << '\n';
        success = false;
    }

    sqlite3_finalize(stmt);

    return success;
}
// ==========================================
// DELETE EXERCISE
// ==========================================

bool DatabaseManager::deleteExercise(int id) {

    const char* sql = "DELETE FROM Exercises WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(
        database,
        sql,
        -1,
        &stmt,
        nullptr
    ) != SQLITE_OK) {

        std::cout << "Delete query failed: "
                  << sqlite3_errmsg(database) << '\n';

        return false;
    }

    sqlite3_bind_int(stmt, 1, id);

    bool success = sqlite3_step(stmt) == SQLITE_DONE;

    if (success && sqlite3_changes(database) > 0) {
        std::cout << "Exercise deleted successfully!\n";
    }
    else if (success) {
        std::cout << "No exercise found with ID: " << id << '\n';
        success = false;
    }
    else {
        std::cout << "Failed to delete exercise: "
                  << sqlite3_errmsg(database) << '\n';

        success = false;
    }

    sqlite3_finalize(stmt);

    return success;
}

bool DatabaseManager::addMedia(
    int exerciseId,
    const std::string& platform,
    const std::string& mediaType,
    const std::string& url,
    const std::string& description
) {
    const char* sql =
        "INSERT INTO ExerciseMedia "
        "(exercise_id, platform, media_type, url, description) "
        "VALUES (?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(database, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Media query failed: "
                  << sqlite3_errmsg(database) << "\n";
        return false;
    }

    sqlite3_bind_int(stmt, 1, exerciseId);
    sqlite3_bind_text(stmt, 2, platform.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, mediaType.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, url.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, description.c_str(), -1, SQLITE_TRANSIENT);

    bool success = sqlite3_step(stmt) == SQLITE_DONE;

    if (success) {
        std::cout << "Media added successfully! Media ID: "
                  << sqlite3_last_insert_rowid(database) << "\n";
    } else {
        std::cout << "Failed to add media: "
                  << sqlite3_errmsg(database) << "\n";
    }

    sqlite3_finalize(stmt);
    return success;
}

void DatabaseManager::viewMedia(int exerciseId) {
    const char* sql =
        "SELECT media_id, platform, media_type, url, description "
        "FROM ExerciseMedia WHERE exercise_id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(database, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Media query failed: "
                  << sqlite3_errmsg(database) << "\n";
        return;
    }

    sqlite3_bind_int(stmt, 1, exerciseId);

    bool found = false;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        found = true;

        std::cout << "\nMedia ID: "
                  << sqlite3_column_int(stmt, 0);

        std::cout << "\nPlatform: "
                  << sqlite3_column_text(stmt, 1);

        std::cout << "\nMedia Type: "
                  << sqlite3_column_text(stmt, 2);

        std::cout << "\nURL: "
                  << sqlite3_column_text(stmt, 3);

        std::cout << "\nDescription: "
                  << sqlite3_column_text(stmt, 4);

        std::cout << "\n-----------------------------\n";
    }

    if (!found) {
        std::cout << "No media found for this exercise.\n";
    }

    sqlite3_finalize(stmt);
}

bool DatabaseManager::deleteMedia(int mediaId) {
    const char* sql =
        "DELETE FROM ExerciseMedia WHERE media_id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(database, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Delete media query failed: "
                  << sqlite3_errmsg(database) << "\n";
        return false;
    }

    sqlite3_bind_int(stmt, 1, mediaId);

    bool success = sqlite3_step(stmt) == SQLITE_DONE;

    if (success && sqlite3_changes(database) > 0) {
        std::cout << "Media deleted successfully!\n";
    } else if (success) {
        std::cout << "Media ID not found.\n";
        success = false;
    } else {
        std::cout << "Failed to delete media: "
                  << sqlite3_errmsg(database) << "\n";
        success = false;
    }

    sqlite3_finalize(stmt);
    return success;
}



bool DatabaseManager::exerciseExists(int exerciseId) {
    const char* sql =
        "SELECT id FROM Exercises WHERE id = ?;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(database, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Exercise validation failed: "
                  << sqlite3_errmsg(database) << "\n";
        return false;
    }

    sqlite3_bind_int(stmt, 1, exerciseId);

    bool exists = sqlite3_step(stmt) == SQLITE_ROW;

    sqlite3_finalize(stmt);

    return exists;
}

