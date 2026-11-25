
#include <iostream>
#include <limits>
#include <string>
#include "DatabaseManager.h"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showMenu() {
    cout << "\n";
    cout << "====================================\n";
    cout << "       DARKANGEL GYM MANAGER        \n";
    cout << "====================================\n";
    cout << "1. Add Exercise\n";
    cout << "2. View All Exercises\n";
    cout << "3. Search Exercises\n";
    cout << "4. Edit Exercise\n";
    cout << "5. Delete Exercise\n";
    cout << "------------------------------------\n";
    cout << "6. Add Exercise Media\n";
    cout << "7. View Exercise Media\n";
    cout << "8. Delete Exercise Media\n";
    cout << "9. Edit Exercise Media\n";
    cout << "------------------------------------\n";
    cout << "0. Exit\n";
    cout << "====================================\n";
    cout << "Enter your choice: ";
}

int main() {

    DatabaseManager db("data/gym_manager.db");

    if (!db.isConnected()) {
        return 1;
    }

    if (!db.createTables()) {
        return 1;
    }

    int choice = -1;

    do {
        showMenu();

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            clearInput();
            choice = -1;
            continue;
        }

        switch (choice) {

            // ADD EXERCISE
            case 1: {
                string name, muscleGroup, equipment;
                int sets, reps;
                double weight;

                clearInput();

                cout << "\n--- ADD NEW EXERCISE ---\n";

                cout << "Exercise Name: ";
                getline(cin, name);

                cout << "Muscle Group: ";
                getline(cin, muscleGroup);

                cout << "Equipment: ";
                getline(cin, equipment);

                cout << "Sets: ";
                if (!(cin >> sets) || sets <= 0) {
                    cout << "Invalid sets.\n";
                    clearInput();
                    break;
                }

                cout << "Reps: ";
                if (!(cin >> reps) || reps <= 0) {
                    cout << "Invalid reps.\n";
                    clearInput();
                    break;
                }

                cout << "Weight (kg): ";
                if (!(cin >> weight) || weight < 0) {
                    cout << "Invalid weight.\n";
                    clearInput();
                    break;
                }

                clearInput();

                db.addExercise(name, muscleGroup, equipment,
                               sets, reps, weight);
                break;
            }

            // VIEW ALL EXERCISES
            case 2:
                db.viewExercises();
                break;

            // SEARCH EXERCISES
            case 3: {
                string keyword;

                clearInput();

                cout << "\n--- SEARCH EXERCISE ---\n";
                cout << "Enter exercise name, muscle group or equipment: ";

                getline(cin, keyword);

                if (keyword.empty()) {
                    cout << "Search keyword cannot be empty.\n";
                    break;
                }

                db.searchExercises(keyword);
                break;
            }

            // EDIT EXERCISE
            case 4: {
                int id, sets, reps;
                string name, muscleGroup, equipment;
                double weight;

                clearInput();

                cout << "\n--- EDIT EXERCISE ---\n";
                cout << "Enter Exercise ID: ";

                if (!(cin >> id) || id <= 0) {
                    cout << "Invalid exercise ID.\n";
                    clearInput();
                    break;
                }

                clearInput();

                cout << "New Exercise Name: ";
                getline(cin, name);

                cout << "New Muscle Group: ";
                getline(cin, muscleGroup);

                cout << "New Equipment: ";
                getline(cin, equipment);

                cout << "New Sets: ";
                if (!(cin >> sets) || sets <= 0) {
                    cout << "Invalid sets.\n";
                    clearInput();
                    break;
                }

                cout << "New Reps: ";
                if (!(cin >> reps) || reps <= 0) {
                    cout << "Invalid reps.\n";
                    clearInput();
                    break;
                }

                cout << "New Weight (kg): ";
                if (!(cin >> weight) || weight < 0) {
                    cout << "Invalid weight.\n";
                    clearInput();
                    break;
                }

                clearInput();

                db.updateExercise(id, name, muscleGroup,
                                  equipment, sets, reps, weight);
                break;
            }

            // DELETE EXERCISE
            case 5: {
                int id;
                char confirmation;

                cout << "\n--- DELETE EXERCISE ---\n";

                db.viewExercises();

                cout << "\nEnter Exercise ID to delete: ";

                if (!(cin >> id) || id <= 0) {
                    cout << "Invalid exercise ID.\n";
                    clearInput();
                    break;
                }

                cout << "Are you sure? (y/n): ";
                cin >> confirmation;
                clearInput();

                if (confirmation == 'y' || confirmation == 'Y') {
                    db.deleteExercise(id);
                } else {
                    cout << "Deletion cancelled.\n";
                }

                break;
            }

            // ADD EXERCISE MEDIA
            case 6: {
                int exerciseId;
                string platform, mediaType, url, description;

                clearInput();

                cout << "\n--- ADD EXERCISE MEDIA ---\n";

                db.viewExercises();

                cout << "\nEnter Exercise ID: ";

                if (!(cin >> exerciseId) || exerciseId <= 0) {
                    cout << "Invalid exercise ID.\n";
                    clearInput();
                    break;
                }

                clearInput();

                if (!db.exerciseExists(exerciseId)) {
                    cout << "Exercise ID " << exerciseId
                         << " does not exist. Media was not added.\n";
                    break;
                }

                cout << "Platform (YouTube/Instagram/Facebook/Other): ";
                getline(cin, platform);

                cout << "Media Type (Image/Video/Link): ";
                getline(cin, mediaType);

                cout << "Media URL: ";
                getline(cin, url);

                cout << "Description: ";
                getline(cin, description);

                if (platform.empty() || mediaType.empty() || url.empty()) {
                    cout << "Platform, media type and URL are required.\n";
                    break;
                }

                db.addMedia(
                    exerciseId,
                    platform,
                    mediaType,
                    url,
                    description
                );

                break;
            }

            // VIEW EXERCISE MEDIA
            case 7: {
                int exerciseId;

                cout << "\n--- VIEW EXERCISE MEDIA ---\n";
                cout << "Enter Exercise ID: ";

                if (!(cin >> exerciseId) || exerciseId <= 0) {
                    cout << "Invalid exercise ID.\n";
                    clearInput();
                    break;
                }

                clearInput();

                if (!db.exerciseExists(exerciseId)) {
                    cout << "Exercise ID does not exist.\n";
                    break;
                }

                db.viewMedia(exerciseId);
                break;
            }

            // DELETE EXERCISE MEDIA
            case 8: {
                int mediaId;

                cout << "\n--- DELETE EXERCISE MEDIA ---\n";
                cout << "Enter Media ID: ";

                if (!(cin >> mediaId) || mediaId <= 0) {
                    cout << "Invalid media ID.\n";
                    clearInput();
                    break;
                }

                clearInput();

                db.deleteMedia(mediaId);
                break;
            }

            // EDIT EXERCISE MEDIA
            case 9: {
                int exerciseId, mediaId;
                string platform, mediaType, url, description;

                clearInput();

                cout << "\n--- EDIT EXERCISE MEDIA ---\n";

                db.viewExercises();

                cout << "\nEnter Exercise ID: ";

                if (!(cin >> exerciseId) || exerciseId <= 0) {
                    cout << "Invalid exercise ID.\n";
                    clearInput();
                    break;
                }

                clearInput();

                if (!db.exerciseExists(exerciseId)) {
                    cout << "Exercise ID does not exist.\n";
                    break;
                }

                db.viewMedia(exerciseId);

                cout << "\nEnter Media ID to edit: ";

                if (!(cin >> mediaId) || mediaId <= 0) {
                    cout << "Invalid media ID.\n";
                    clearInput();
                    break;
                }

                clearInput();

                cout << "New Platform: ";
                getline(cin, platform);

                cout << "New Media Type (Image/Video/Link): ";
                getline(cin, mediaType);

                cout << "New Media URL: ";
                getline(cin, url);

                cout << "New Description: ";
                getline(cin, description);

                if (platform.empty() || mediaType.empty() || url.empty()) {
                    cout << "Platform, media type and URL are required.\n";
                    break;
                }

                db.updateMedia(
                    mediaId,
                    exerciseId,
                    platform,
                    mediaType,
                    url,
                    description
                );

                break;
            }

            // EXIT
            case 0:
                cout << "\nThank you for using DarkAngel Gym Manager!\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
