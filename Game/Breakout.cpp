#include "lab_m1/Breakout/Game/Breakout.h"

#include <vector>
#include <string>
#include <iostream>

using namespace std;
using namespace breakout;


Breakout::Breakout()
{
}


Breakout::~Breakout()
{
}


void Breakout::Init()
{
    /*glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);*/

    editor = std::make_unique<Editor>();
    editor->Init(window->GetResolution());

    editor->GenerateMeshes(0.05f, 0.2f);
    for (auto mesh : editor->editorMeshes)
        AddMeshToList(mesh);
}

void Breakout::FrameStart()
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Breakout::RenderScene(bool isEditorScene)
{
    if (isEditorScene)
    {
        for (Mesh* mesh : editor->editorMeshes)
        {
            RenderMesh2D(mesh, glm::mat3(1), glm::vec3(0.2f, 0.4f, 1.0f));
        }
    }
}

void Breakout::Update(float deltaTimeSeconds)
{
    glViewport(0, 0, window->props.resolution.x, window->props.resolution.y);
	RenderScene(true);
}

void Breakout::FrameEnd()
{

}

void Breakout::OnInputUpdate(float deltaTime, int mods)
{
    
}


void Breakout::OnKeyPress(int key, int mods)
{
    
}


void Breakout::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Breakout::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
}


void Breakout::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Breakout::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Breakout::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Breakout::OnWindowResize(int width, int height)
{
    glViewport(0, 0, width, height);
}
