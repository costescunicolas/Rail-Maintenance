#include "GameWorld.h"

GameWorld::GameWorld()
{
    width = 25;
    height = 20;    
	brokenTime = 0.0f;
    reliefColors = {
            { ReliefType::PLAIN,    glm::vec3(0.2f, 0.8f, 0.2f) },
            { ReliefType::RIVER,    glm::vec3(0.2f, 0.4f, 0.9f) }, 
            { ReliefType::MOUNTAIN, glm::vec3(0.55f, 0.27f, 0.07f) }
    };

	stations = {StationType::CIRCULAR_STATION, StationType::PYRAMIDAL_STATION, StationType::RECTANGULAR_STATION};
	stationToPosition = {
		{StationType::CIRCULAR_STATION, glm::vec3(21.0f, 0.0f, 10.5f)},
		{StationType::PYRAMIDAL_STATION, glm::vec3(10.5f, 1.0f, 1.0f)},
		{StationType::RECTANGULAR_STATION, glm::vec3(1.0f, 0.0f, 10.5f)}
	};

    generateMap();
    generateTrack();
	totalRails = 0;
	brokenRails = 0;

	Rail* curr = railRoad;
	do {
		totalRails++;
		curr = curr->next;
	} while (curr != railRoad);

}

GameWorld::~GameWorld()
{
}

glm::vec3 GameWorld::getColor(ReliefType type)
{
    if (reliefColors.find(type) != reliefColors.end()) {
        return reliefColors[type];
    }

    return glm::vec3(0, 0, 0);
}

void GameWorld::generateMap() {

    mapData.resize(height, vector<ReliefType>(width, ReliefType::PLAIN));

    int mtnX_Start = 1; 
    int mtnX_End   = 12; 
    int mtnZ_Start = 1;  
    int mtnZ_End   = 8;  

    for (int z = mtnZ_Start; z <= mtnZ_End; z++) {
        for (int x = mtnX_Start; x <= mtnX_End; x++) {
            mapData[z][x] = ReliefType::MOUNTAIN;
        }
    }

    for (int x = 18; x < width; x++) {
        mapData[3][x] = ReliefType::RIVER;
        mapData[4][x] = ReliefType::RIVER; 
    }

    for (int z = 3; z <= 10; z++) {
        mapData[z][18] = ReliefType::RIVER;
        mapData[z][19] = ReliefType::RIVER; 
    }

    for (int x = 8; x <= 19; x++) {
        mapData[10][x] = ReliefType::RIVER;
        mapData[11][x] = ReliefType::RIVER;
    }

    for (int z = 10; z < height; z++) {
        mapData[z][8] = ReliefType::RIVER;
        mapData[z][9] = ReliefType::RIVER;
    }
}

void GameWorld::addRail(int x, int z, glm::vec3 entryPoint, glm::vec3 exitPoint, float rotDegrees)
{
    Rail* newRail = new Rail();
    
    newRail->position = glm::vec3(x, 0, z);
    
    newRail->startPosition = entryPoint;
    newRail->endPosition = exitPoint;
    
    newRail->rotation = RADIANS(rotDegrees);
    
    if (z >= 0 && z < height && x >= 0 && x < width) {
        newRail->type = mapData[z][x];
    } else {
        newRail->type = ReliefType::PLAIN;
    }

    if (railRoad == nullptr) {
        railRoad = newRail;
        newRail->next = newRail;
        newRail->prev = newRail;
    } else {
        Rail* last = railRoad->prev;
        
        last->next = newRail;
        newRail->prev = last;
        
        newRail->next = railRoad;
        railRoad->prev = newRail;
    }
}


void GameWorld::generateTrack() {
    railRoad = nullptr; 

    int xLeft = 2;
    int xRight = 22;
    int zTop = 2;
    int zBottom = 16;

    for (int x = xLeft; x < xRight; x++) {
        addRail(x, zTop, glm::vec3(x, 0, zTop), glm::vec3(x + 1, 0, zTop), 0);
    }

    for (int z = zTop; z < zBottom; z++) {
        addRail(xRight, z, glm::vec3(xRight, 0, z), glm::vec3(xRight, 0, z + 1), 270);
    }

    for (int x = xRight; x > xLeft; x--) {
        addRail(x, zBottom, glm::vec3(x, 0, zBottom), glm::vec3(x - 1, 0, zBottom), 180);
    }

    for (int z = zBottom; z > zTop; z--) {
        addRail(xLeft, z, glm::vec3(xLeft, 0, z), glm::vec3(xLeft, 0, z - 1), 90);
    }
}

void GameWorld::breakRandomRail(float deltaTime)
{
	brokenTime += deltaTime;
	if (brokenTime > 5.0f) {
		int target = rand() % totalRails;

		Rail* rail = railRoad;

		for (int i = 0; i < target; i++) {
			rail = rail->next;
		}

		if (!rail->broken) {
			rail->broken = true;
		}
		brokenRails++;
		brokenTime = 0.0f;
	}
}

glm::vec3 GameWorld::chooseRandomStation()
{
	int randomIndex = rand() % 3;
	StationType randomStation = stations[randomIndex];

	return stationToPosition[randomStation];
}	