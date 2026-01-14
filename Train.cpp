#include "Train.h"
#include <iostream>

Train::Train()
{
    speed = 2.0f;
	hasDestination = false;
	waitingTime = 0.0f;
	isWaiting = false;
	isBlocked = false;
}

Train::~Train()
{
}

void Train::Init(Rail* startRail, string trainName)
{
	name = trainName;
    if (startRail == nullptr) return;

    locomotive.currentRail = startRail;
    locomotive.progress = 0.5f;

    if (startRail->prev != nullptr) {
        wagon.currentRail = startRail->prev;
        wagon.progress = 0.5f; 
    } else {
        wagon.currentRail = startRail;
        wagon.progress = 0.0f;
    }

    UpdateCarMovement(locomotive, 0.0f);
    UpdateCarMovement(wagon, 0.0f);
}

void Train::Update(float deltaTime, GameWorld& world, Train& otherTrain)
{	
	if (name == "normal" && (locomotive.currentRail->next->broken || locomotive.currentRail->broken)) {
		blockedTime += deltaTime;
		isBlocked = true;
		if (blockedTime > 30.0f) {
			world.gameOver = true;
		} else {
			return;
		}

	} else if ((name == "express" 
		&& ((locomotive.currentRail->next->next->next->broken && locomotive.currentRail->next == otherTrain.wagon.currentRail)
		|| locomotive.currentRail->next->broken))) {
			world.gameOver = true;
	} else if (name == "normal") {
		blockedTime = 0.0f;
		isBlocked = false;
	}

	if (!hasDestination) {
		stationDestination = world.chooseRandomStation();
		hasDestination = true;
	}

	float dist = glm::distance(wagon.position + glm::vec3(0.5, 0, 0.5), stationDestination);
	float trainDist = glm::distance(locomotive.position, otherTrain.locomotive.position);
	
	if (dist < 2.0f) {
		isWaiting = true;
		if (isWaiting) {
			waitingTime += deltaTime;
			if (waitingTime > 5.0f) {
				hasDestination = false;	
				isWaiting = false;
				waitingTime = 0.0f;
			}
			return;
		}
		
	} else if (otherTrain.isWaiting && trainDist < 4.0f 
		&& (locomotive.currentRail->next == otherTrain.wagon.currentRail 
		|| locomotive.currentRail->next->next == otherTrain.wagon.currentRail)) {
		return;	
	}

    UpdateCarMovement(locomotive, deltaTime);
    UpdateCarMovement(wagon, deltaTime);
}

void Train::UpdateCarMovement(TrainCar& car, float deltaTime)
{
    if (car.currentRail == nullptr) return;
    car.progress += deltaTime * speed;

    if (car.progress >= 1.0f) {
        car.progress = 0;
        car.currentRail = car.currentRail->next;
		
    }
   
    glm::vec3 startPos = car.currentRail->startPosition;
    glm::vec3 endPos   = car.currentRail->endPosition;
    car.position = glm::mix(startPos, endPos, car.progress);
	car.rotation = car.currentRail->rotation;
}