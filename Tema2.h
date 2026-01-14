#pragma once

#include "components/simple_scene.h"
#include "lab_m1/Tema2/camera.h"
#include "lab_m1/Tema2/mesh3D.h"
#include "lab_m1/Tema2/GameWorld.h"
#include "lab_m1/Tema2/Train.h"
#include "lab_m1/Tema2/Handcar.h"
#include "components/text_renderer.h"

namespace m1
{
    class Tema2 : public gfxc::SimpleScene
    {
     public:
         Tema2();
         ~Tema2();

         void Init() override;

     private:
         void FrameStart() override;
         void Update(float deltaTimeSeconds) override;
         void FrameEnd() override;

         void RenderMesh(Mesh *mesh, Shader *shader, const glm::mat4 &modelMatrix) override;

         void OnInputUpdate(float deltaTime, int mods) override;
         void OnKeyPress(int key, int mods) override;
         void OnKeyRelease(int key, int mods) override;
         void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
         void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
         void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
         void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
         void OnWindowResize(int width, int height) override;

     private:

         void drawRelief(ReliefType type, glm::mat4 modelMatrix);
         void drawMap();
         void renderSimpleRail(const Rail* rail);
         void renderLocomotive(glm::vec3 position, float rotation, string name);
         void renderWagon(glm::vec3 position, float rotation, string name);
         void renderTrain(string name);
         void drawRailsRoad();
         void drawStations();
         void renderHandcar();
         void showTime(float deltaTime);
         void showScore();
         void showBrokenRails();
         void drawGameOver();
         void renderMinimap(float deltaTime);
         void showWarnings();

         implemented::GameCamera *camera;
         glm::mat4 projectionMatrix;
         bool renderCameraTarget;
         float fov;
         float left;
         float right;
         float bottom;
         float top;
         float isOrtho;
        // TODO(student): If you need any other class variables, define them here.

         GameWorld world;
         Train trainNormal;
         Train trainExpress;
         Handcar handcar;
         float gameTime;

         gfxc::TextRenderer* textRenderer;
    };
}   // namespace m1

