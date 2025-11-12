#include "lab_m1/Breakout/Game/Editor.h"
#include "lab_m1/Breakout/Game/MeshFactory.h"
#include "lab_m1/Breakout/Game/Colors.h"

#include <iostream>
#include <queue>

using namespace std;
using namespace breakout;
using namespace gfxc;

Editor::Editor()
{
}

Editor::~Editor() = default;

void Editor::Init(const glm::vec2& resolution, int gridWidth, int gridHeight)
{
    this->resolution = resolution;
    designGridBottomLeft = glm::vec2(0, 0);
    designGridWidth = gridWidth;
    designGridHeight = gridHeight;
	currentBlocks = 0;
}

UIElement Editor::GenerateUIElement(const std::string& name, glm::vec2& position, float width, float height, BlockID type, Mesh* mesh, bool visible, int number, glm::ivec2& matrixPos)
{
    UIElement element;
    element.name = name;
    element.position = position;
    element.width = width;
    element.height = height;
    element.type = type;
    element.mesh = mesh;
	element.visible = visible;
	element.number = number;
	element.matrixPos = matrixPos;
    return element;
}

std::vector<UIElement> Editor::GenerateDesignGridMeshes(float xOffset, float yOffset, float spaceBetweenCells, float width, float height)
{
	float xSpace = width + spaceBetweenCells;
	float ySpace = height + spaceBetweenCells;
    designGridMeshes.clear();
	currentBlocks = 0;
    // Generate grid
    for (int i = 0; i < designGridHeight; i++)
    {
        for (int j = 0; j < designGridWidth; j++)
        {
            glm::vec3 pos(designGridBottomLeft.x + xOffset + j * xSpace,designGridBottomLeft.y + yOffset + i * ySpace, 0);
            std::string name = "designGrid_block_" + std::to_string(j) + "_" + std::to_string(i);

            Mesh* block = MeshFactory::CreateRectangle(name, pos, Colors::BLUE, width, height);
			UIElement element = GenerateUIElement(name, glm::vec2(pos.x, pos.y), width, height, BlockID::NONE, block, true, 0, glm::ivec2 (i, j));
            designGridMeshes.push_back(element);
        }
    }
    return designGridMeshes;
}

std::vector<Mesh*> Editor::GenerateBorderMeshes(float leftBarWidth ,float borderThickness, glm::ivec2 resolution)
{
    borderMeshes.clear();

    float width = static_cast<float>(resolution.x);
    float height = static_cast<float>(resolution.y);

	// Generate borders
    borderMeshes.push_back(MeshFactory::CreateRectangle("bottom_border", glm::vec3(0, 0, 0), Colors::RED, width, borderThickness));
    borderMeshes.push_back(MeshFactory::CreateRectangle("top_border", glm::vec3(0, height - borderThickness, 0), Colors::RED, width, borderThickness));
    borderMeshes.push_back(MeshFactory::CreateRectangle("left_border", glm::vec3(0, 0, 0), Colors::RED, borderThickness, height));
    borderMeshes.push_back(MeshFactory::CreateRectangle("right_border", glm::vec3(width - borderThickness, 0, 0), Colors::RED, borderThickness, height));
    borderMeshes.push_back(MeshFactory::CreateRectangle("left_bar_border", glm::vec3(leftBarWidth, 0, 0), Colors::RED, borderThickness, height));
    borderMeshes.push_back(MeshFactory::CreateRectangle("left_bar_inner_divider1", glm::vec3(0, 200, 0), Colors::RED, 500, borderThickness));
    borderMeshes.push_back(MeshFactory::CreateRectangle("left_bar_inner_divider2", glm::vec3(0, 400, 0), Colors::RED, 500, borderThickness));
    borderMeshes.push_back(MeshFactory::CreateRectangle("left_bar_inner_divider3", glm::vec3(0, 700, 0), Colors::RED, 500, borderThickness));
    borderMeshes.push_back(MeshFactory::CreateRectangle("left_bar_inner_divider4", glm::vec3(0, 900, 0), Colors::RED, 500, borderThickness));

	backgroundMesh = MeshFactory::CreateRectangle("background", glm::vec3(0, 0, -10), Colors::BLUE_BLACK, width, height);

    return borderMeshes;
}

std::vector<UIElement> Editor::GenerateRemainingBlocksMeshes(float xOffset, float yOffset, float spaceBetweenCells, float width, float height)
{
	currentBlocks = 0;
	remainingBlocksMeshes.clear();

    float xSpace = width + spaceBetweenCells;

	// Generate remaining blocks
    for (int i = 0; i < MAX_BLOCKS; i++)
    {
        glm::vec3 pos(designGridBottomLeft.x + xOffset + i * xSpace, designGridBottomLeft.y + yOffset, 0);
        std::string name = "green_block_" + std::to_string(i);

        Mesh* block = MeshFactory::CreateRectangle(name, pos, Colors::GREEN, width, height);
		UIElement element = GenerateUIElement(name, glm::vec2(pos.x, pos.y), width, height, BlockID::REMAINING_BLOCK, block, true, i + 1, glm::ivec2(-1, -1));
        remainingBlocksMeshes.push_back(element);
    }

    float buttonX = designGridBottomLeft.x + xOffset + 14 * xSpace;
    float buttonY = designGridBottomLeft.y + yOffset;

	// Generate start button
    Mesh* startButton = MeshFactory::CreateStartButton("start_button", glm::vec3(buttonX, buttonY, 0), Colors::GREEN, width, height);
	UIElement startButtonElement = GenerateUIElement("start_button", glm::vec2(buttonX, buttonY), width, height, BlockID::START_BUTTON, startButton, true, 0 , glm::ivec2(-1, -1));
    remainingBlocksMeshes.push_back(startButtonElement);

    for (int i = 0; i < currentMaxBlocks; i++)
    {
        remainingBlocksMeshes[i].visible = true;
	}
    for (int i = currentMaxBlocks; i < MAX_BLOCKS; i++)
    {
        remainingBlocksMeshes[i].visible = false;
    }

    return remainingBlocksMeshes;
}

UIElement Editor::GenerateSolidBlock(float xOffset, float yOffset, float width, float height)
{
    glm::vec3 pos(designGridBottomLeft.x + xOffset, designGridBottomLeft.y + yOffset, 0);
    std::string name = "Solid_block";
    Mesh* mesh = MeshFactory::CreateRectangle(name, pos, Colors::GRAY, width, height);
    solidBlock = GenerateUIElement(name, glm::vec2(pos.x, pos.y), width, height, BlockID::SOLID_BLOCK, mesh, true, 0, glm::ivec2(-1, -1));
	return solidBlock;
}

void Editor::StartDraggingSolidBlock(const glm::vec2& mousePos)
{
	UIElement* element = GetElementUnderMouse(mousePos);

    if (element && element->type == SOLID_BLOCK)
    {
        draggedBlock = new UIElement(solidBlock);
		draggedBlock->type = SOLID_BLOCK_IN_GRID;
		draggedBlock->name = "dragged_solid_block_" + std::to_string(solidBlock.position.x) + "_" + std::to_string(solidBlock.position.y);
        draggedBlock->position = glm::vec2(mousePos.x - draggedBlock->width / 2, resolution.y - mousePos.y - draggedBlock->height / 2);
        draggedBlock->mesh = MeshFactory::CreateRectangle(draggedBlock->name, glm::vec3(draggedBlock->position.x, draggedBlock->position.y, 1), Colors::GRAY, draggedBlock->width, draggedBlock->height);
        isDraggingSolidBlock = true;
    }
}

void Editor::DragSolidBlock(const glm::vec2& mousePos)
{
    if (isDraggingSolidBlock && draggedBlock)
    {
        draggedBlock->position = glm::vec2(mousePos.x - draggedBlock->width / 2, resolution.y - mousePos.y - draggedBlock->height / 2);
        draggedBlock->mesh = MeshFactory::CreateRectangle(draggedBlock->name, glm::vec3(draggedBlock->position.x, draggedBlock->position.y, 1), Colors::GRAY, draggedBlock->width, draggedBlock->height);
    }
}

void Editor::ReleaseSolidBlock(const glm::vec2& mousePos)
{
    if (!isDraggingSolidBlock || !draggedBlock) return;

	// check collision with design grid cells
    UIElement* element = GetElementUnderMouse(mousePos);
    if (element && element->type == NONE && currentBlocks < currentMaxBlocks)
    {
        draggedBlock->position = element->position;
        draggedBlock->matrixPos = element->matrixPos;
        draggedBlock->mesh = MeshFactory::CreateRectangle(draggedBlock->name, glm::vec3(draggedBlock->position.x - 10.0f, draggedBlock->position.y - 10.0f, 1), Colors::GRAY, draggedBlock->width, draggedBlock->height);
        designGridMeshes.push_back(*draggedBlock);
        remainingBlocksMeshes[currentMaxBlocks - currentBlocks - 1].visible = false;
        currentBlocks++;
	}

    delete draggedBlock;
    draggedBlock = nullptr;
    isDraggingSolidBlock = false;
}

void Editor::RemoveSolidBlock(const glm::vec2& mousePos)
{
	if (currentBlocks == 0) return;
	// invert y coordinate
    glm::vec2 worldMousePos(mousePos.x, resolution.y - mousePos.y);

    UIElement* element = GetElementUnderMouse(mousePos);

    if (element && element->type == SOLID_BLOCK_IN_GRID)
    {
		// make iterator for the element to be removed
        std::vector<UIElement>::iterator it = std::find_if(designGridMeshes.begin(), designGridMeshes.end(), [&](const UIElement& el)
        {
            return &el == element;
        });
		// erase the element if found
        if (it != designGridMeshes.end())
        {
            designGridMeshes.erase(it);
			currentBlocks--;
			remainingBlocksMeshes[currentMaxBlocks - currentBlocks - 1].visible = true;
        }
    }
}

bool Editor::CheckBlocksConnection()
{
	// Create a temporary grid to mark occupied cells
	int nrBlocks = 0;
    std::vector<std::vector<bool>> tempGrid(designGridHeight, std::vector<bool>(designGridWidth, false));
    for (const auto& element : designGridMeshes)
    {
        if (element.type == SOLID_BLOCK_IN_GRID)
        {
			tempGrid[element.matrixPos.x][element.matrixPos.y] = true;
			nrBlocks++;
        }
    }
	// 0 blocks are not allowed
    if (nrBlocks == 0)
    {
        return false;
    }
	// 1 block is connected
    if (nrBlocks == 1)
    {
		designedShip = tempGrid;
        return true;
    }

	// Find the first occupied cell to start BFS
    glm::ivec2 start(-1, -1);
    for (int i = 0; i < designGridHeight && start.x == -1; i++)
    {
        for (int j = 0; j < designGridWidth; j++)
        {
            if (tempGrid[i][j])
            {
                start = glm::ivec2(i, j);
                break;
            }
        }
    }

    // BFS
    std::vector<std::vector<bool>> visited(designGridHeight, std::vector<bool>(designGridWidth, false));
    std::vector<glm::ivec2> directions = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} }; // up, down, left, right
    std::queue<glm::ivec2> q;
    q.push(start);
    visited[start.x][start.y] = true;
    int connectedBlocks = 1;

    while (!q.empty())
    {
        glm::ivec2 cur = q.front();
        q.pop();

        for (glm::ivec2 d : directions)
        {
            int neighbouri = cur.x + d.x;
            int neighbourj = cur.y + d.y;

            if (neighbouri >= 0 && neighbouri < designGridHeight && neighbourj >= 0 && neighbourj < designGridWidth)
            {
                if (tempGrid[neighbouri][neighbourj] && !visited[neighbouri][neighbourj])
                {
                    visited[neighbouri][neighbourj] = true;
                    q.push(glm::ivec2(neighbouri, neighbourj));
                    connectedBlocks++;
                    if(connectedBlocks == nrBlocks)
                    {
						// found all blocks and are connected
                        break;
					}
                }
            }
        }
    }
    if (connectedBlocks == nrBlocks)
    {
        designedShip = tempGrid;
        return true;
    }
	return false;
}

bool Editor::CheckStartButtonClicked(const glm::vec2& mousePos)
{
    UIElement* element = GetElementUnderMouse(mousePos);
    if (element && element->type == START_BUTTON)
    {
        return true;
    }
    return false;
}

void Editor::IncreaseBlockCapacity()
{
	if (currentMaxBlocks >= MAX_BLOCKS) return;
	currentMaxBlocks++;
    for (int i = 0; i < MAX_BLOCKS; i++)
    {
        if (remainingBlocksMeshes[i].visible == false)
        {
            remainingBlocksMeshes[i].visible = true;
            break;
        }
    }
}

UIElement* Editor::GetElementUnderMouse(const glm::vec2& mousePos)
{
	// Invert y coordinate
	float posy = resolution.y - mousePos.y;

	// check in designGridMeshes SolidBlocks
    for (auto& element : designGridMeshes) {
        bool insideX = mousePos.x >= element.position.x && mousePos.x <= (element.position.x + element.width);
        bool insideY = posy >= element.position.y && posy <= (element.position.y + element.height);
        if (insideX && insideY && element.type == SOLID_BLOCK_IN_GRID)
        {
            return &element;
        }
    }

	// check in designGridMeshes blue blocks
    for (auto& element : designGridMeshes) {
        bool insideX = mousePos.x >= element.position.x && mousePos.x <= (element.position.x + element.width);
        bool insideY = posy >= element.position.y && posy <= (element.position.y + element.height);
        if (insideX && insideY)
        {
            return &element;
        }
    }

    // check in remainingBlocksMeshes
    for (auto& element : remainingBlocksMeshes) {
        bool insideX = mousePos.x >= element.position.x && mousePos.x <= (element.position.x + element.width);
        bool insideY = posy >= element.position.y && posy <= (element.position.y + element.height);
        if (insideX && insideY && element.type == START_BUTTON)
        {
            return &element;
        }
    }

    bool insideX = mousePos.x >= solidBlock.position.x && mousePos.x <= (solidBlock.position.x + solidBlock.width);
    bool insideY = posy >= solidBlock.position.y && posy <= (solidBlock.position.y + solidBlock.height);
    if (insideX && insideY)
    {
        return &solidBlock;
    }

    return nullptr;
}

UpgradeID Editor::GetUpgradeButtonUnderMouse(const glm::vec2& mousePos)
{
    // Invert y coordinate
    float posY = resolution.y - mousePos.y;
    bool insideX = mousePos.x >= 5.0f && mousePos.x <= 500.0f;

    if (insideX && posY >= 0 && posY < 200) return EXTRA_LIFE;
    else if (insideX && posY >= 200 + 5.0f && posY < 400) return EXTRA_BLOCK;
    else if (insideX && posY >= 700 + 5.0f && posY < 900) return DOUBLE_DAMAGE;

    return NO_UPGRADE;
}
