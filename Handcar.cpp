#include "Handcar.h"

Handcar::Handcar()
{
}

Handcar::~Handcar()
{
}

void Handcar::Init(Rail* startRail)
{
	speed = 5.0f; 
	position = glm::vec3(15, 0, 16);
	currentRail = startRail;
	movingHandlerTime = 0.0f;
	score = 0;

	while (currentRail->next != startRail) {
		if (currentRail->position == position) {
			break;
		}
		currentRail = currentRail->next;
	}

	rotation = currentRail->rotation;
	handlerRotation = 0.0f;
}

void Handcar::updateHandcar(float deltaTime, int key)
{	
	movingHandlerTime += deltaTime;
	handlerRotation = sin(movingHandlerTime * 3.0f) * 0.5f;

	if (key == GLFW_KEY_D && position.x < 22 && position.z >= 16) {
		position.x += deltaTime * speed;
		if (position.x > currentRail->startPosition.x) {
			currentRail = currentRail->prev;
		}
	} else if (key == GLFW_KEY_A && position.x > 2 && position.z >= 16) {
		position.x -= deltaTime * speed;
		if (position.x < currentRail->endPosition.x) {
			currentRail = currentRail->next;
			//cout << currentRail->startPosition << " " << currentRail->endPosition << " " << position << endl;
		}
	} else if (key == GLFW_KEY_W && position.x >= 22 && position.z > 2) {
		position.z -= deltaTime * speed;
		if (position.z < currentRail->startPosition.z) {
			currentRail = currentRail->prev;
			//cout << currentRail->startPosition << " " << currentRail->endPosition << " " << position << endl;
		}
	} else if (key == GLFW_KEY_S && position.x >= 22 && position.z < 16) {
		position.z += deltaTime * speed;
		if (position.z > currentRail->endPosition.z) {
			currentRail = currentRail->next;
			//cout << currentRail->startPosition << " " << currentRail->endPosition << " " << position << endl;
		}
	} else if (key == GLFW_KEY_A && position.z <= 2 && position.x > 2) {
		position.x -= deltaTime * speed;
		if (position.x < currentRail->startPosition.x) {
			currentRail = currentRail->prev;
			//cout << currentRail->startPosition << " " << currentRail->endPosition << " " << position << endl;
		} 
	} else if (key == GLFW_KEY_D && position.z <= 2 && position.x < 22) {
		position.x += deltaTime * speed;
		if (position.x > currentRail->endPosition.x) {
			currentRail = currentRail->next;
			//cout << currentRail->startPosition << " " << currentRail->endPosition << " " << position << endl;
		}
	} else if (key == GLFW_KEY_W && position.x <= 2 && position.z > 2) {
		position.z -= deltaTime * speed;
		if (position.z < currentRail->endPosition.z) {
			currentRail = currentRail->next;
		}
	} else if (key == GLFW_KEY_S && position.x <= 2 && position.z < 16) {
		position.z += deltaTime * speed;
		if (position.z > currentRail->startPosition.z) {
			currentRail = currentRail->prev;
		}
	}
	rotation = currentRail->rotation;
}

void Handcar::buildRail(GameWorld& world)
{
	Rail* nearbyRail = currentRail;

	vector<Rail*> railsToCheck = {nearbyRail, nearbyRail->next, nearbyRail->prev};

	Rail* targetRail = nullptr;
	float minDistance = INT_MAX;

	for (auto rail : railsToCheck) {
		if (rail->broken) {
			float dist = glm::distance(position, rail->position);
			if (dist < 2.5f && dist < minDistance) {
				minDistance = dist;
				targetRail = rail;
			}
		}
	}
	
	if (targetRail != nullptr) {
		targetRail->broken = false;
		score++;
		world.brokenRails--;
	}
}
