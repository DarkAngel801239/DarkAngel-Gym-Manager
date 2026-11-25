#ifndef EXERCISE_MEDIA_H
#define EXERCISE_MEDIA_H

#include <string>

class ExerciseMedia {
private:
    int mediaId;
    int exerciseId;
    std::string platform;
    std::string mediaType;
    std::string url;
    std::string description;

public:
    ExerciseMedia(
        int mediaId,
        int exerciseId,
        std::string platform,
        std::string mediaType,
        std::string url,
        std::string description
    );

    int getMediaId() const;
    int getExerciseId() const;
    std::string getPlatform() const;
    std::string getMediaType() const;
    std::string getUrl() const;
    std::string getDescription() const;

    void display() const;
};

#endif