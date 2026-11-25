#include "ExerciseMedia.h"
#include <iostream>

// Constructor
ExerciseMedia::ExerciseMedia(
    int mediaId,
    int exerciseId,
    std::string platform,
    std::string mediaType,
    std::string url,
    std::string description
)
    : mediaId(mediaId),
      exerciseId(exerciseId),
      platform(platform),
      mediaType(mediaType),
      url(url),
      description(description) {
}

// Getters
int ExerciseMedia::getMediaId() const {
    return mediaId;
}

int ExerciseMedia::getExerciseId() const {
    return exerciseId;
}

std::string ExerciseMedia::getPlatform() const {
    return platform;
}

std::string ExerciseMedia::getMediaType() const {
    return mediaType;
}

std::string ExerciseMedia::getUrl() const {
    return url;
}

std::string ExerciseMedia::getDescription() const {
    return description;
}

// Display function
void ExerciseMedia::display() const {
    std::cout << "\n--- EXERCISE MEDIA ---\n";
    std::cout << "Media ID: " << mediaId << '\n';
    std::cout << "Exercise ID: " << exerciseId << '\n';
    std::cout << "Platform: " << platform << '\n';
    std::cout << "Type: " << mediaType << '\n';
    std::cout << "URL: " << url << '\n';
    std::cout << "Description: " << description << '\n';
}