#include "Exercise.h"

Exercise::Exercise(int id, std::string name,
                    std::string muscleGroup,
                std::string equipment,
                int sets, int reps, double weight)
                : id (id),
                name(name),
                muscleGroup(muscleGroup),
                equipment(equipment),
                sets(sets),
                reps(reps),
                weight(weight) {

                }

                int Exercise::getId() const {
                    return id;
                }   

                std::string Exercise::getName() const {
                    return name;
                }

                std::string Exercise::getMuscleGroup() const {
                    return muscleGroup;
                }

                std::string Exercise::getEquipment() const {
                    return equipment;
                }

                int Exercise::getSets() const {
                    return sets;
                }

                int Exercise::getReps() const {
                    return reps;
                }

                double Exercise::getWeight() const {
                    return weight;
                }
