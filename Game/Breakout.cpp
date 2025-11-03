#include "lab_m1/Breakout/Game/Breakout.h"
#include "lab_m1/Breakout/Game/Colors.h"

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
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    editor = std::make_unique<Editor>();
    editor->Init(window->GetResolution(), 15, 10);

    editor->GenerateBorderMeshes(500.0f, 5.0f, resolution);
    editor->GenerateDesignGridMeshes(550.0f, 40.0f, 20.0f, 70.0f, 70.0f);
	editor->GenerateRemainingBlocksMeshes(550.0f, 970.0f, 20.0f, 70.0f, 70.0f);
	editor->GenerateSolidBlock(215.0f, 500.0f, 90.0f, 90.0f);
}

void Breakout::FrameStart()
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Breakout::RenderScene(MeshesID id, bool startEnabled)
{
    if (id == MESH_DESIGN_GRID)
    {
        for (auto gridElement : editor->designGridMeshes)
        {
            if (gridElement.visible)
            {
                if (gridElement.type == BlockID::SOLID_BLOCK_IN_GRID) {
                    RenderMesh2D(gridElement.mesh, glm::mat3(1), Colors::GRAY);
                }
                else
                {
                    RenderMesh2D(gridElement.mesh, glm::mat3(1), Colors::BLUE);
                }
            }
        }
    }
    else if (id == MESH_BORDER)
    {
        for (Mesh * mesh : editor->borderMeshes)
        {
            RenderMesh2D(mesh, glm::mat3(1), Colors::RED);
        }
    }
    else if (id == MESH_REMAINING_BLOCKS)
    {
        for (auto block : editor->remainingBlocksMeshes)
        {
            if (block.visible)
            {
                if (block.type == BlockID::START_BUTTON && !startEnabled)
                {
                    RenderMesh2D(block.mesh, glm::mat3(1), Colors::RED);
                }
                else
                {
                    RenderMesh2D(block.mesh, glm::mat3(1), Colors::GREEN);
                }
            }
        }
    }
    else if (id == MESH_SOLID_BLOCK)
    {
        RenderMesh2D(editor->solidBlock.mesh, glm::mat3(1), Colors::GRAY);
    }
    else if (id == MESH_DRAGGED_BLOCK)
    {
        if (editor->isDraggingSolidBlock && editor->draggedBlock)
        {
            RenderMesh2D(editor->draggedBlock->mesh, glm::mat3(1), Colors::GRAY);
        }
	}
}

void Breakout::Update(float deltaTimeSeconds)
{
    glViewport(0, 0, window->props.resolution.x, window->props.resolution.y);
    RenderScene(MESH_BORDER, false);
	RenderScene(MESH_DESIGN_GRID, false);
	RenderScene(MESH_SOLID_BLOCK, false);
	RenderScene(MESH_DRAGGED_BLOCK, false);
	bool canStart = editor->CheckBlocksConnection();
    RenderScene(MESH_REMAINING_BLOCKS, canStart);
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
    editor->DragSolidBlock(glm::vec2(mouseX, mouseY));
}


void Breakout::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    
    if (button == 1)
    {
        editor->StartDraggingSolidBlock(glm::vec2(mouseX, mouseY));
    }
    else if (button == 2)
    {
        editor->RemoveSolidBlock(glm::vec2(mouseX, mouseY));
    }
}


void Breakout::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    if (button == 1)
    {
        editor->ReleaseSolidBlock(glm::vec2(mouseX, mouseY));
    }
}


void Breakout::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Breakout::OnWindowResize(int width, int height)
{
    glViewport(0, 0, width, height);
}
