#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include "utils/glm_utils.h"

using namespace std;

enum class ReliefType
{
	PLAIN = 1,
	RIVER = 2,
	MOUNTAIN = 3
};

enum class StationType
{
	CIRCULAR_STATION = 1,
	PYRAMIDAL_STATION = 2,
	RECTANGULAR_STATION = 3
};

struct Rail
{
	glm::vec3 startPosition;
	glm::vec3 endPosition;

	glm::vec3 position;
	float rotation;
	bool broken;

	Rail* next;
	Rail* prev;
	ReliefType type;

	Rail()
	{
		next = nullptr;
		prev = nullptr;
		type = ReliefType::PLAIN;
		rotation = 0;
		broken = false;
	}
};

class GameWorld
{
public:

	unordered_map<ReliefType, glm::vec3> reliefColors;
	vector<vector<ReliefType>> mapData;

	vector<StationType> stations;
	unordered_map<StationType, glm::vec3> stationToPosition;
	int width;
	int height;
	Rail* railRoad;
	int totalRails;
	float brokenTime;
	int brokenRails;
	bool gameOver;

	GameWorld();
	~GameWorld();
	
	glm::vec3 getColor(ReliefType type);
	void generateMap();
	void addRail(int x, int z, glm::vec3 entryPoint, glm::vec3 exitPoint, float rotDegrees);
	void generateTrack();
	void breakRandomRail(float deltaTime);
	glm::vec3 chooseRandomStation();

private:
};