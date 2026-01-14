#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include "utils/glm_utils.h"
#include "components/simple_scene.h"
#include "GameWorld.h"

using namespace std;


class Handcar
{
public:

	Handcar();
	~Handcar();

	void Init(Rail* startRail);

	float speed;
	glm::vec3 position;
	float rotation;
	Rail* currentRail;
	float handlerRotation;
	float movingHandlerTime;
	int score;

	void updateHandcar(float deltaTime, int key);
	void buildRail(GameWorld& world);

private:

};