#ifndef EXERCISE_H
#define EXERCISE_H

#include <string>

class Exercise {
    private: 
    int id;
    std::string name;
    std::string muscleGroup;
    std::string equipment;
    int sets;
    int reps;
    double weight;

    public:  
    public:
    Exercise(int id, std::string name,
             std::string muscleGroup,
             std::string equipment,
             int sets, int reps, double weight);

    int getId() const;
    std::string getName() const;
    std::string getMuscleGroup() const;
    std::string getEquipment() const;
    int getSets() const;
    int getReps() const;
    double getWeight() const;

};

#endif