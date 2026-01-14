#include "lab_m1/Tema2/Tema2.h"

#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;
using namespace m1;

Tema2::Tema2()
{
}

Tema2::~Tema2()
{
}

void Tema2::Init()
{
    renderCameraTarget = false;

    camera = new implemented::GameCamera();
    camera->Set(glm::vec3(12, 15, 25), glm::vec3(12, 0, 10), glm::vec3(0, 1, 0));

    world = GameWorld();
    trainNormal = Train();
    trainExpress = Train();
    handcar = Handcar();
    if (world.railRoad != nullptr) {
        trainNormal.Init(world.railRoad, "normal");
        trainExpress.Init(world.railRoad->prev->prev->prev, "express");
    }
    handcar.Init(world.railRoad);
    gameTime = 0.0f;

    glm::ivec2 resolution = window->GetResolution();

    textRenderer = new gfxc::TextRenderer(window->props.selfDir, resolution.x, resolution.y);
    textRenderer->Load(PATH_JOIN(window->props.selfDir, "assets", "fonts", "Hack-Bold.ttf"), 18);

    {
        Mesh* mesh = new Mesh("box");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    {
        Mesh* mesh = new Mesh("sphere");
        mesh->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
        meshes[mesh->GetMeshID()] = mesh;
    }

    AddMeshToList(mesh3D::CreateSquare("square_plain", world.getColor(ReliefType::PLAIN)));
    AddMeshToList(mesh3D::CreateSquare("square_river", world.getColor(ReliefType::RIVER)));
    AddMeshToList(mesh3D::CreateSquare("square_mountain", world.getColor(ReliefType::MOUNTAIN)));
    AddMeshToList(mesh3D::CreateSquare("rail_dark", glm::vec3(0.1f, 0.1f, 0.1f)));
    AddMeshToList(mesh3D::CreateSquare("rail_light", glm::vec3(0.7f, 0.7f, 0.7f)));

    AddMeshToList(mesh3D::CreateCube("green_cabinet", glm::vec3(0.0f, 1.0f, 0.0f)));
    AddMeshToList(mesh3D::CreateCylinder("blue_engine", glm::vec3(0.0f, 0.0f, 1.0f)));
    AddMeshToList(mesh3D::CreateCube("yellow_frame", glm::vec3(1.0f, 1.0f, 0.0f)));
    AddMeshToList(mesh3D::CreateCylinder("red_wheel", glm::vec3(1.0f, 0.0f, 0.0f)));

    AddMeshToList(mesh3D::CreateCube("silver_cabinet", glm::vec3(0.99, 0.9f, 0.9f)));
    AddMeshToList(mesh3D::CreateCylinder("grey_engine", glm::vec3(0.6f, 0.6f, 0.6f)));
    AddMeshToList(mesh3D::CreateCube("red_frame", glm::vec3(0.8f, 0.0f, 0.0f)));
    AddMeshToList(mesh3D::CreateCylinder("black_wheel", glm::vec3(0.1f, 0.1f, 0.1f)));

    AddMeshToList(mesh3D::CreatePyramid("pyramid_orange", glm::vec3(1.0f, 0.5f, 0.0f)));
    AddMeshToList(mesh3D::CreateCube("station_simple_red", glm::vec3(1.0f, 0.0f, 0.0f)));

    AddMeshToList(mesh3D::CreateCube("handcar_body", glm::vec3(1.0f, 0.6f, 0.1f))); 
    AddMeshToList(mesh3D::CreateCylinder("handcar_wheel", glm::vec3(0.2f, 0.2f, 0.2f)));
    AddMeshToList(mesh3D::CreateCylinder("handcar_handle_grey", glm::vec3(0.3f, 0.3f, 0.3f)));
    AddMeshToList(mesh3D::CreateCylinder("handcar_handle_green", glm::vec3(0.2f, 0.8f, 0.2f)));

    //AddMeshToList(mesh3D::CreateCube("rail_broken", glm::vec3(1.0f, 0.0f, 0.0f)));
    AddMeshToList(mesh3D::CreateParallelogram("rail_broken", glm::vec3(1.0f, 0.0f, 0.0f)));
    
    projectionMatrix = glm::perspective(RADIANS(60), window->props.aspectRatio, 0.01f, 200.0f);
    fov = RADIANS(60.0f);
    left = 0;
    right = 0;
    bottom = 0;
    top = 0;
    isOrtho = false;
}

void Tema2::drawRelief(ReliefType type, glm::mat4 modelMatrix)
{
    if (type == ReliefType::PLAIN) {
        RenderMesh(meshes["square_plain"], shaders["VertexColor"], modelMatrix);
    } else if (type == ReliefType::RIVER) {
        RenderMesh(meshes["square_river"], shaders["VertexColor"], modelMatrix);
    } else if (type == ReliefType::MOUNTAIN) {
        RenderMesh(meshes["square_mountain"], shaders["VertexColor"], modelMatrix);
    }
}

void Tema2::drawMap()
{
    for (int z = 0; z < world.height; z++) {
        for (int x = 0; x < world.width; x++) {
            ReliefType type = world.mapData[z][x];
            glm::mat4 modelMatrix = glm::mat4(1);
            modelMatrix = glm::translate(modelMatrix, glm::vec3(x, 0, z));
            drawRelief(type, modelMatrix);
        }
    }
}

void Tema2::renderSimpleRail(const Rail* rail)
{
    glm::vec3 position = rail->position;
    float rotation = rail->rotation;

    int gridX = (int)round(position.x);
    int gridZ = (int)round(position.z);
    ReliefType type = ReliefType::PLAIN;
    
    if (gridX >= 0 && gridX < world.width && gridZ >= 0 && gridZ < world.height) {
        type = world.mapData[gridZ][gridX];
    }

    glm::mat4 baseMatrix = glm::mat4(1);
    baseMatrix = glm::translate(baseMatrix, position);
    baseMatrix = glm::translate(baseMatrix, glm::vec3(0.5f, 0.01f, 0.5f));
    baseMatrix = glm::rotate(baseMatrix, rotation, glm::vec3(0, 1, 0));
    baseMatrix = glm::translate(baseMatrix, glm::vec3(-0.5f, 0, -0.5f));

    if (rail->broken) {
        RenderMesh(meshes["rail_broken"], shaders["VertexColor"], baseMatrix);
        return;
    }

    glm::mat4 railMatrix = baseMatrix;

    if (type == ReliefType::PLAIN)
    {
        glm::mat4 m = glm::scale(railMatrix, glm::vec3(1.0f, 1.0f, 1.0f));
        RenderMesh(meshes["rail_dark"], shaders["VertexColor"], m);
    }
    else if (type == ReliefType::RIVER)
    {
        for (int i = 0; i < 4; i++) 
        {
            glm::mat4 m = glm::translate(railMatrix, glm::vec3(0, 0, i * 0.25f));
            m = glm::scale(m, glm::vec3(1.0f, 1.0f, 0.25f));

            if (i == 1 || i == 2) RenderMesh(meshes["rail_dark"], shaders["VertexColor"], m);
            else            RenderMesh(meshes["rail_light"], shaders["VertexColor"], m);
        }
    }
    else if (type == ReliefType::MOUNTAIN)
    {
        for (int i = 0; i < 4; i++) 
        {
            glm::mat4 m = glm::translate(railMatrix, glm::vec3(i * 0.25f, 0, 0));
            m = glm::scale(m, glm::vec3(0.25f, 1.0f, 1.0f)); 

            if (i % 2 == 0) RenderMesh(meshes["rail_dark"], shaders["VertexColor"], m);
            else            RenderMesh(meshes["rail_light"], shaders["VertexColor"], m);
        }
    }
}

void Tema2::renderLocomotive(glm::vec3 position, float rotation, string name)
{
    string wheel;
    string frame;
    string cabinet;
    string engine;

    if (name == "normal") {
        wheel = "red_wheel";
        frame = "yellow_frame";
        cabinet = "green_cabinet";
        engine = "blue_engine";
    } else {
        wheel = "black_wheel";
        frame = "red_frame";
        cabinet = "silver_cabinet";
        engine = "grey_engine";
    }

    glm::mat4 trainMatrix = glm::mat4(1);
    trainMatrix = glm::translate(trainMatrix, position + glm::vec3(0.5f, 0, 0.5f));
    trainMatrix = glm::rotate(trainMatrix, rotation, glm::vec3(0, 1, 0));

    float lungimeTren = 1.0f;
    float latimeSina = 0.9f; 
    float distantaRotiZ = latimeSina / 2.0f; 

    int nrRoti = 7;
    float diametruRoata = lungimeTren / nrRoti; 
    float razaRoata = diametruRoata / 2.0f;

    float inaltimeSasiu = 0.1f;
    float ySasiu = diametruRoata; 

    for (int i = 0; i < nrRoti; i++)
    {
        float xRoata = -0.5f + 2 * razaRoata + (i * diametruRoata);

        {
            glm::mat4 wheelMat = glm::translate(trainMatrix, glm::vec3(xRoata, 0, distantaRotiZ));
            wheelMat = glm::rotate(wheelMat, RADIANS(90), glm::vec3(1, 0, 0)); 
            wheelMat = glm::scale(wheelMat, glm::vec3(diametruRoata, 0.05f, diametruRoata));
            wheelMat = glm::translate(wheelMat, glm::vec3(-0.5f, -0.5f, -0.5f));

            RenderMesh(meshes[wheel], shaders["VertexColor"], wheelMat);
        }

        {
            glm::mat4 wheelMat = glm::translate(trainMatrix, glm::vec3(xRoata, 0, -distantaRotiZ));
            wheelMat = glm::rotate(wheelMat, RADIANS(90), glm::vec3(1, 0, 0));
            wheelMat = glm::scale(wheelMat, glm::vec3(diametruRoata, 0.05f, diametruRoata));
            wheelMat = glm::translate(wheelMat, glm::vec3(-0.5f, -0.5f, -0.5f));

            RenderMesh(meshes[wheel], shaders["VertexColor"], wheelMat);
        }
    }

    {
        glm::mat4 chassisMatrix = trainMatrix;
        chassisMatrix = glm::translate(chassisMatrix, glm::vec3(0, ySasiu + (inaltimeSasiu / 2.0f), 0));
        chassisMatrix = glm::scale(chassisMatrix, glm::vec3(1.0f, inaltimeSasiu, 1.0f));
        RenderMesh(meshes[frame], shaders["VertexColor"], chassisMatrix);
    }

    float yCorp = ySasiu + inaltimeSasiu; 
    float lungimeCabina = 0.35f;
    float lungimeMotor = 0.65f;

    {
        float xCabina = -0.5f + (lungimeCabina / 2.0f);
        glm::mat4 cab = glm::translate(trainMatrix, glm::vec3(xCabina, yCorp + 0.25f, 0));
        cab = glm::scale(cab, glm::vec3(lungimeCabina, 0.5f, 1.0f));
        RenderMesh(meshes[cabinet], shaders["VertexColor"], cab);
    }

    {
        float xMotor = -0.5f + lungimeCabina + (lungimeMotor / 2.0f);
        glm::mat4 eng = glm::translate(trainMatrix, glm::vec3(xMotor, yCorp + 0.2f, 0));
        eng = glm::rotate(eng, RADIANS(-90), glm::vec3(0, 0, 1));
        eng = glm::scale(eng, glm::vec3(0.4f, lungimeMotor, 0.4f));
        eng = glm::translate(eng, glm::vec3(0.0f, -0.5f, 0.0f));
        RenderMesh(meshes[engine], shaders["VertexColor"], eng);
    }
}

void Tema2::renderWagon(glm::vec3 position, float rotation, string name)
{
    string wheel;
    string frame;
    string cabinet;
    
    if (name == "normal") {
        wheel = "red_wheel";
        frame = "yellow_frame";
        cabinet = "green_cabinet";
    } else {
        wheel = "black_wheel";
        frame = "red_frame";
        cabinet = "silver_cabinet";
    }

    glm::mat4 trainMatrix = glm::mat4(1);
    trainMatrix = glm::translate(trainMatrix, position + glm::vec3(0.5f, 0, 0.5f));
    trainMatrix = glm::rotate(trainMatrix, rotation, glm::vec3(0, 1, 0));

    float lungimeTren = 1.0f;
    float latimeSina = 0.9f; 
    float distantaRotiZ = latimeSina / 2.0f; 

    float diametruRoata = 1.0f / 7.0f;
    float inaltimeSasiu = 0.1f;
    float ySasiu = diametruRoata;

    for (int i = 0; i < 2; i++)
    {
        float xRoata;
        if (i == 0) xRoata = -0.25f;
        else        xRoata =  0.25f;

        {
            glm::mat4 wheelMat = glm::translate(trainMatrix, glm::vec3(xRoata, 0, distantaRotiZ));
            wheelMat = glm::rotate(wheelMat, RADIANS(90), glm::vec3(1, 0, 0)); 
            wheelMat = glm::scale(wheelMat, glm::vec3(diametruRoata, 0.05f, diametruRoata));
            wheelMat = glm::translate(wheelMat, glm::vec3(-0.5f, -0.5f, -0.5f));

            RenderMesh(meshes[wheel], shaders["VertexColor"], wheelMat);
        }

        {
            glm::mat4 wheelMat = glm::translate(trainMatrix, glm::vec3(xRoata, 0, -distantaRotiZ));
            wheelMat = glm::rotate(wheelMat, RADIANS(90), glm::vec3(1, 0, 0));
            wheelMat = glm::scale(wheelMat, glm::vec3(diametruRoata, 0.05f, diametruRoata));
            wheelMat = glm::translate(wheelMat, glm::vec3(-0.5f, -0.5f, -0.5f));

            RenderMesh(meshes[wheel], shaders["VertexColor"], wheelMat);
        }
    }

    {
        glm::mat4 chassisMatrix = trainMatrix;
        chassisMatrix = glm::translate(chassisMatrix, glm::vec3(0, ySasiu + (inaltimeSasiu / 2.0f), 0));
        chassisMatrix = glm::scale(chassisMatrix, glm::vec3(1.0f, inaltimeSasiu, 1.0f));
        RenderMesh(meshes[frame], shaders["VertexColor"], chassisMatrix);
    }

    float yCorp = ySasiu + inaltimeSasiu;
    
    {
        glm::mat4 body = glm::translate(trainMatrix, glm::vec3(0, yCorp + 0.25f, 0));
        body = glm::scale(body, glm::vec3(1.0f, 0.5f, 1.0f));
        RenderMesh(meshes[cabinet], shaders["VertexColor"], body);
    }
}

void Tema2::renderTrain(string name) {
    Train train = name == "normal" ? trainNormal : trainExpress;
    renderLocomotive(train.locomotive.position, train.locomotive.rotation, name);
    renderWagon(train.wagon.position, train.wagon.rotation, name);
}

void Tema2::showTime(float deltaTime)
{
    gameTime += deltaTime;

    int totalSeconds = (int)gameTime;
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds% 60;

    stringstream ss;
    ss << "Time: " << setfill('0') << setw(2) << minutes << ":"
        << setfill('0') << setw(2) << seconds;

    textRenderer->RenderText(ss.str(), 5.0f, 5.0f, 1.0f, glm::vec3(1, 1, 1));
}

void Tema2::showScore()
{   
    string scoreText = "Score: " + to_string(handcar.score); 
    textRenderer->RenderText(scoreText, 150.0f, 5.0f, 1.0f, glm::vec3(1, 1, 1));
}

void Tema2::showBrokenRails()
{
    string railsText = "Broken: " + to_string(world.brokenRails);
    textRenderer->RenderText(railsText, 280.0f, 5.0f, 1.0f);
}

void Tema2::renderHandcar()
{
    glm::mat4 baseMatrix = glm::mat4(1);
    baseMatrix = glm::translate(baseMatrix, handcar.position + glm::vec3(0.5f, 0.5f, 0.5f));
    baseMatrix = glm::rotate(baseMatrix, handcar.rotation, glm::vec3(0, 1, 0));

    {
        glm::mat4 m = baseMatrix;
        m = glm::translate(m, glm::vec3(0, -0.1f, 0));
        m = glm::scale(m, glm::vec3(1.2f, 0.2f, 1.0f)); 
        RenderMesh(meshes["handcar_body"], shaders["VertexColor"], m);
    }

    float latimeSina = 0.9f; 
    float distantaRotiZ = latimeSina / 2.0f;
    float distantaRotiX = 0.45f;
    float wheelRadius = 0.15f;
    float wheelDiameter = wheelRadius * 2.0f;

    for(int i = -1; i <= 1; i += 2) 
    {
        float xPos = i * distantaRotiX;
        {
            glm::mat4 m = baseMatrix;
            m = glm::translate(m, glm::vec3(xPos, -0.35f + 0.01f, distantaRotiZ));
            m = glm::rotate(m, RADIANS(90), glm::vec3(1, 0, 0)); // Rotație pe X (ca la locomotivă)
            m = glm::scale(m, glm::vec3(wheelDiameter, 0.05f, wheelDiameter));
            m = glm::translate(m, glm::vec3(0, -0.5f, 0)); // Centrare
            RenderMesh(meshes["handcar_wheel"], shaders["VertexColor"], m);
        }

        {
            glm::mat4 m = baseMatrix;
            m = glm::translate(m, glm::vec3(xPos, -0.35f + 0.01f, -distantaRotiZ));
            m = glm::rotate(m, RADIANS(90), glm::vec3(1, 0, 0)); 
            m = glm::scale(m, glm::vec3(wheelDiameter, 0.05f, wheelDiameter));
            m = glm::translate(m, glm::vec3(0, -0.5f, 0)); // Centrare
            RenderMesh(meshes["handcar_wheel"], shaders["VertexColor"], m);
        }
    }

    {
        glm::mat4 m = baseMatrix;
        m = glm::translate(m, glm::vec3(0, 0.2f, 0));
        m = glm::scale(m, glm::vec3(0.2f, 0.5f, 0.2f));
        RenderMesh(meshes["handcar_body"], shaders["VertexColor"], m);
    }

    {
        glm::mat4 handleMatrix = baseMatrix;
        handleMatrix = glm::translate(handleMatrix, glm::vec3(0, 0.45f, 0)); 
        handleMatrix = glm::rotate(handleMatrix, handcar.handlerRotation, glm::vec3(0, 0, 1)); 

        {
            glm::mat4 m = handleMatrix;
            m = glm::rotate(m, RADIANS(-90), glm::vec3(0, 0, 1));
            m = glm::scale(m, glm::vec3(0.08f, 0.8f, 0.08f)); 
            
            // Centrare
            m = glm::translate(m, glm::vec3(0, -0.5f, 0)); 
            RenderMesh(meshes["handcar_handle_grey"], shaders["VertexColor"], m);
        }
        
        for(int i=-1; i<=1; i+=2) {
             glm::mat4 m = handleMatrix;
             m = glm::translate(m, glm::vec3(i * 0.35f, 0, 0)); 
             m = glm::rotate(m, RADIANS(90), glm::vec3(1, 0, 0));
             
             m = glm::scale(m, glm::vec3(0.06f, 0.4f, 0.06f));
             m = glm::translate(m, glm::vec3(0, -0.5f, 0));
             RenderMesh(meshes["handcar_handle_green"], shaders["VertexColor"], m);
        }
    }
}

void Tema2::drawRailsRoad()
{
    if (world.railRoad != nullptr) 
    {
        Rail* currentRail = world.railRoad;
        
        do {
            renderSimpleRail(currentRail);
            currentRail = currentRail->next;
        } while (currentRail != world.railRoad && currentRail != nullptr);
    }
}

void Tema2::drawStations()
{
    {
        glm::mat4 modelMatrix = glm::mat4(1);
   
        modelMatrix = glm::translate(modelMatrix, glm::vec3(10.5f, 1.0f, 1.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2, 2, 2));
        RenderMesh(meshes["pyramid_orange"], shaders["VertexColor"], modelMatrix);
    }

    {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(21.0f, 0.0f, 10.5f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2.0f, 2.0f, 2.0f));
        RenderMesh(meshes["sphere"], shaders["Simple"], modelMatrix);
    }

    {
        glm::mat4 modelMatrix = glm::mat4(1);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(1.0f, 0.0f, 10.5f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2.0f, 2.0f, 2.0f));
        RenderMesh(meshes["station_simple_red"], shaders["VertexColor"], modelMatrix);
    }
}

void Tema2::drawGameOver()
{
    glm::ivec2 resolution = window->GetResolution();
    float centerX = resolution.x / 2.0f;
    float centerY = resolution.y / 2.0f;
    
    textRenderer->RenderText("GAME OVER!", centerX - 180.0f, centerY - 100.0f, 4.0f, glm::vec3(1.0f, 0.0f, 0.0f));
    
    std::string scoreStr = "Final Score: " + std::to_string(handcar.score);
    
    textRenderer->RenderText(scoreStr, centerX - 100.0f, centerY + 20.0f, 2.0f, glm::vec3(1.0f, 1.0f, 1.0f));
    
    int totalSeconds = (int)gameTime;
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;

    std::stringstream ss;
    ss << "Total Time: " << std::setfill('0') << std::setw(2) << minutes << ":" 
       << std::setfill('0') << std::setw(2) << seconds;

    textRenderer->RenderText(ss.str(), centerX - 100.0f, centerY + 70.0f, 2.0f, glm::vec3(1.0f, 1.0f, 0.0f));

    textRenderer->RenderText("Press ESC to Exit", centerX - 90.0f, centerY + 150.0f, 1.0f, glm::vec3(0.8f, 0.8f, 0.8f));
}

void Tema2::renderMinimap(float deltaTime)
{
    implemented::GameCamera* mainCamera = camera;
    glm::mat4 mainProjection = projectionMatrix;
    glm::ivec2 resolution = window->GetResolution();

    int mapWidth = 300;
    int mapHeight = 200;
    int padding = 20;

    glViewport(resolution.x - mapWidth - padding, resolution.y - mapHeight - padding, mapWidth, mapHeight);

    glClear(GL_DEPTH_BUFFER_BIT);

    camera = new implemented::GameCamera();
    float centerX = world.width / 2.0f;
    float centerZ = world.height / 2.0f;
    
    camera->Set(glm::vec3(centerX, 50.0f, centerZ), glm::vec3(centerX, 0.0f, centerZ), glm::vec3(0, 0, -1));

    projectionMatrix = glm::ortho(-centerX - 1.0f, centerX + 1.0f, -centerZ - 1.0f, centerZ + 1.0f, 0.1f, 100.0f);

    if (world.railRoad != nullptr) {
        Rail* curr = world.railRoad;
        do {
            glm::mat4 modelMatrix = glm::mat4(1);
            modelMatrix = glm::translate(modelMatrix, curr->position + glm::vec3(0.5f, 0, 0.5f));
            modelMatrix = glm::scale(modelMatrix, glm::vec3(0.8f, 1.0f, 0.8f));

            if (curr->broken) {
                RenderMesh(meshes["rail_broken"], shaders["VertexColor"], modelMatrix);
            } else {
                RenderMesh(meshes["rail_light"], shaders["VertexColor"], modelMatrix);
            }
            curr = curr->next;
        } while (curr != world.railRoad);
    }

    {
        glm::mat4 playerMatrix = glm::mat4(1);
        playerMatrix = glm::translate(playerMatrix, handcar.position + glm::vec3(0.75f, 1.5f, 0.75f));
        playerMatrix = glm::scale(playerMatrix, glm::vec3(1.5f)); 
        RenderMesh(meshes["blue_engine"], shaders["VertexColor"], playerMatrix);
    }
    
    {
        glm::mat4 trainMat = glm::mat4(1);
        trainMat = glm::translate(trainMat, trainNormal.locomotive.position + glm::vec3(0.75f, 1.5f, 0.75f));
        trainMat = glm::scale(trainMat, glm::vec3(1.5f)); 
        RenderMesh(meshes["yellow_frame"], shaders["VertexColor"], trainMat);
    }

    {
        glm::mat4 trainMat = glm::mat4(1);
        trainMat = glm::translate(trainMat, trainExpress.locomotive.position + glm::vec3(0.75f, 1.5f, 0.75f));
        trainMat = glm::scale(trainMat, glm::vec3(1.5f));
        RenderMesh(meshes["red_frame"], shaders["VertexColor"], trainMat);
    }

    delete camera; 
    camera = mainCamera;
    projectionMatrix = mainProjection;
    
    glViewport(0, 0, resolution.x, resolution.y);
}

void Tema2::showWarnings()
{
    if(trainNormal.isBlocked) {
        float timeLeft = 30.0f - trainNormal.blockedTime;
        glm::ivec2 res = window->GetResolution();

        stringstream ss;
        ss << "WARNING! Train Blocked! Remaining Time: " << std::fixed << std::setprecision(1) << timeLeft << "s";
        
        textRenderer->RenderText(ss.str(), res.x / 2.0f - 400.0f, 50.0f, 1.5f, glm::vec3(1.0f, 0.0f, 0.0f));
    }
}

void Tema2::FrameStart()
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
}


void Tema2::Update(float deltaTimeSeconds)
{
    if (world.gameOver) {
        drawGameOver();
    } else {
        renderMinimap(deltaTimeSeconds);
        showTime(deltaTimeSeconds);
        showWarnings();
        drawMap();
        drawRailsRoad();
        drawStations();
        trainNormal.Update(deltaTimeSeconds, world, trainExpress);
        trainExpress.Update(deltaTimeSeconds, world, trainNormal);
        renderTrain("normal");
        renderTrain("express");
        renderHandcar();
        showScore();
            world.breakRandomRail(deltaTimeSeconds);
        showBrokenRails();

        if (renderCameraTarget)
        {
            glm::mat4 modelMatrix = glm::mat4(1);
            modelMatrix = glm::translate(modelMatrix, camera->GetTargetPosition());
            modelMatrix = glm::scale(modelMatrix, glm::vec3(0.1f));
            RenderMesh(meshes["sphere"], shaders["VertexNormal"], modelMatrix);
        }
    }
}

void Tema2::FrameEnd()
{
    //DrawCoordinateSystem(camera->GetViewMatrix(), projectionMatrix);
}

void Tema2::RenderMesh(Mesh * mesh, Shader * shader, const glm::mat4 & modelMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;

    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(camera->GetViewMatrix()));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    mesh->Render();
}

void Tema2::OnInputUpdate(float deltaTime, int mods)
{
        float cameraSpeed = 2.0f;

        if (window->KeyHold(GLFW_KEY_W)) {
            //camera->TranslateForward(cameraSpeed * deltaTime);
            handcar.updateHandcar(deltaTime, GLFW_KEY_W);
        }

        if (window->KeyHold(GLFW_KEY_A)) {
            handcar.updateHandcar(deltaTime, GLFW_KEY_A);
        }

        if (window->KeyHold(GLFW_KEY_S)) {
            //camera->TranslateForward(-cameraSpeed * deltaTime);
            handcar.updateHandcar(deltaTime, GLFW_KEY_S);
        }

        if (window->KeyHold(GLFW_KEY_D)) {
            handcar.updateHandcar(deltaTime, GLFW_KEY_D);
        }

        if (window->KeyHold(GLFW_KEY_Q)) {
            camera->TranslateUpward(-cameraSpeed * deltaTime);
        }   

        if (window->KeyHold(GLFW_KEY_E)) {
            camera->TranslateUpward(cameraSpeed * deltaTime);
        }

        if (window->KeyHold(GLFW_KEY_UP)) {
                // TODO(student): Translate the camera forward
            camera->TranslateForward(cameraSpeed * deltaTime);
        }

        if (window->KeyHold(GLFW_KEY_LEFT)) {
            // TODO(student): Translate the camera to the left
            camera->TranslateRight(-cameraSpeed * deltaTime);
        }

        if (window->KeyHold(GLFW_KEY_DOWN)) {
            // TODO(student): Translate the camera backward
            camera->TranslateForward(-cameraSpeed * deltaTime);
        }

        if (window->KeyHold(GLFW_KEY_RIGHT)) {
            // TODO(student): Translate the camera to the right
            camera->TranslateRight(cameraSpeed * deltaTime);
        }


        if (window->KeyHold(GLFW_KEY_KP_ADD) || window->KeyHold(GLFW_KEY_EQUAL)) {
            fov -= deltaTime;
            if (fov < RADIANS(1.0f)) fov = RADIANS(1.0f);
            projectionMatrix = glm::perspective(fov, window->props.aspectRatio, 0.01f, 200.0f);
        }

        if (window->KeyHold(GLFW_KEY_KP_SUBTRACT) || window->KeyHold(GLFW_KEY_MINUS)) {
            fov += deltaTime;
            if (fov > RADIANS(120.0f)) fov = RADIANS(120.0f);
            projectionMatrix = glm::perspective(fov, window->props.aspectRatio, 0.01f, 200.0f);
        }

        float orthoSpeed = 1.0f * deltaTime;
        if (window->KeyHold(GLFW_KEY_LEFT))  { left   -= orthoSpeed; right += orthoSpeed; }
        if (window->KeyHold(GLFW_KEY_RIGHT)) { left   += orthoSpeed; right -= orthoSpeed; }
        if (window->KeyHold(GLFW_KEY_DOWN))  { bottom -= orthoSpeed; top += orthoSpeed; }
        if (window->KeyHold(GLFW_KEY_UP))    { bottom += orthoSpeed; top -= orthoSpeed; }

        if (isOrtho)
            projectionMatrix = glm::ortho(left, right, bottom, top, 0.01f, 200.0f);
}

void Tema2::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_T)
    {
        renderCameraTarget = !renderCameraTarget;
    }

    if (key == GLFW_KEY_O)
    {
        isOrtho = true;
        float zNear  = 0.01f;
        float zFar   = 200.0f;

        projectionMatrix = glm::ortho(left, right, bottom, top, zNear, zFar);
    }

    if (key == GLFW_KEY_P)
    {
        isOrtho = false;
        float fov = RADIANS(60.0f);
        float aspect = window->props.aspectRatio;
        float zNear = 0.01f;
        float zFar  = 200.0f;

        projectionMatrix = glm::perspective(fov, aspect, zNear, zFar);
    }
    if (key == GLFW_KEY_F) handcar.buildRail(world);
}

void Tema2::OnKeyRelease(int key, int mods)
{
}

void Tema2::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    if (window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        float sensivityOX = 0.001f;
        float sensivityOY = 0.001f;

        if (window->GetSpecialKeyState() == 0) {
            renderCameraTarget = false;
            camera->RotateFirstPerson_OX(-deltaY * sensivityOX);
            camera->RotateFirstPerson_OY(-deltaX * sensivityOY);
        }

        if (window->GetSpecialKeyState() & GLFW_MOD_CONTROL) {
            renderCameraTarget = true;
            camera->RotateThirdPerson_OX(-deltaY * sensivityOX);
            camera->RotateThirdPerson_OY(-deltaX * sensivityOY);
        }
    }
}

void Tema2::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
}

void Tema2::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
}

void Tema2::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}

void Tema2::OnWindowResize(int width, int height)
{
}
