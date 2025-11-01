#include "lab_m1/Breakout/Game/Editor.h"
#include "lab_m1/Breakout/Game/MeshFactory.h"

#include <iostream>

using namespace std;
using namespace breakout;
using namespace gfxc;

Editor::Editor(): designGridWidth(10), designGridHeight(10), designGridCellSize(1.0f), maxBlocks(10), currentBlocks(0),
                  heldBlockType(BlockID::NONE), leftBarWidth(100.0f), topBarHeight(80.0f), startGamePressed(false), mouseWorldPos(0, 0)
{
}

Editor::~Editor() = default;

void Editor::Init(const glm::vec2& resolution)
{
    this->resolution = resolution;
    designGridBottomLeft = glm::vec2(0, 0);
    designGridData.resize(designGridHeight, std::vector<BlockID>(designGridWidth, BlockID::NONE));

    //designGridData.resize(designGridHeight, std::vector<BlockID>(designGridWidth, BlockID::NONE));
    //designGridBottomLeft = glm::vec2(leftBarWidth + 20.0f, topBarHeight + 20.0f);

    //glm::vec3 corner(0, 0, 0);

    //solidBlock.meshName = "solid_block";
    //solidBlock.position = glm::vec2(leftBarWidth / 2.0f, resolution.y - 150.0f);
    //solidBlock.size = 40.0f;
    //solidBlock.type = BlockID::SOLID_BLOCK;

    //startButton.meshName = "start_button";
    //startButton.position = glm::vec2(resolution.x - 150.0f, resolution.y - topBarHeight / 2.0f);
    //startButton.size = 60.0f;
    //startButton.type = BlockID::NONE;

}

void Editor::Update(float deltaTimeSeconds, const glm::vec2& mouseWorldPos)
{
    this->mouseWorldPos = mouseWorldPos;
}

std::vector<Mesh*> Editor::GenerateMeshes(float spaceBetweenCells, float cellSize)
{
	float space = cellSize + spaceBetweenCells;
	editorMeshes.clear();
    for (int i = 0; i < designGridHeight; i++)
    {
        for (int j = 0; j < designGridWidth; j++)
        {
            if (designGridData[i][j] == BlockID::NONE)
            {
                glm::vec3 pos(designGridBottomLeft.x + j * space,designGridBottomLeft.y + i * space,0);
                std::string name = "designGrid_block_" + std::to_string(j) + "_" + std::to_string(i);

                Mesh* block = MeshFactory::CreateSquare(name, pos, glm::vec3(0.2f, 0.4f, 1.0f), cellSize, true);
                editorMeshes.push_back(block);
            }
        }
    }
    return editorMeshes;
}

void Editor::OnMouseMove(const glm::vec2& mouseWorldPos)
{
    this->mouseWorldPos = mouseWorldPos;
}

void Editor::OnMouseBtnPress(const glm::vec2& mouseWorldPos, int button)
{
    //// Check if toolbar item clicked
    //if (CheckCollision(solidBlock.position, solidBlock.size, mouseWorldPos))
    //{
    //    heldBlockType = BlockID::SOLID_BLOCK;
    //    cout << "Selected SOLID_BLOCK" << endl;
    //    return;
    //}

    //// Check if start button clicked
    //if (CheckCollision(startButton.position, startButton.size, mouseWorldPos))
    //{
    //    startGamePressed = true;
    //    cout << "Start game pressed!" << endl;
    //    return;
    //}

    //// Otherwise, place block on grid
    //glm::ivec2 cell = GetGridCellFromPos(mouseWorldPos);
    //if (cell.x >= 0 && cell.x < designGridWidth &&
    //    cell.y >= 0 && cell.y < designGridHeight)
    //{
    //    designGridData[cell.y][cell.x] = heldBlockType;
    //}
}

void Editor::OnMouseBtnRelease(int button)
{
}

void Editor::OnWindowResize(const glm::vec2& newResolution)
{
    resolution = newResolution;
}

bool Editor::IsGameStarting() const
{
    return startGamePressed;
}


bool Editor::CheckCollision(const glm::vec2& center, float size, const glm::vec2& point) const
{
    /*glm::vec2 half = glm::vec2(size / 2.0f);
    return (point.x >= center.x - half.x && point.x <= center.x + half.x &&
        point.y >= center.y - half.y && point.y <= center.y + half.y);*/
	return false;
}

glm::ivec2 Editor::GetGridCellFromPos(const glm::vec2& worldPos) const
{
    /*glm::vec2 localPos = worldPos - designGridBottomLeft;
    int x = static_cast<int>(localPos.x / designGridCellSize);
    int y = static_cast<int>(localPos.y / designGridCellSize);
    return glm::ivec2(x, y);*/
	return glm::ivec2(-1, -1);
}
