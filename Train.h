#pragma once

#include "GameWorld.h" 
#include "utils/glm_utils.h"

struct TrainCar {
    Rail* currentRail;  
    float progress;   
    glm::vec3 position; 
    float rotation;

    TrainCar() : currentRail(nullptr), progress(0.0f), position(0), rotation(0) {}
};

class Train
{
public:
    Train();
    ~Train();
    void Init(Rail* startRail, string trainName);
    void Update(float deltaTime, GameWorld& world, Train& otherTrain);

public:
    TrainCar locomotive;
    TrainCar wagon;
    
	glm::vec3 stationDestination;
	bool hasDestination;
    float speed; 
	float waitingTime;
    float blockedTime;
	bool isWaiting;
    bool isBlocked;
    string name;
private:
    void UpdateCarMovement(TrainCar& car, float deltaTime);
};