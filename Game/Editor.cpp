#include "lab_m1/Breakout/Game/Editor.h"
#include "lab_m1/Breakout/Game/MeshFactory.h"
#include "lab_m1/Breakout/Game/Colors.h"

#include <iostream>

using namespace std;
using namespace breakout;
using namespace gfxc;

Editor::Editor(): mouseWorldPos(0, 0)
{
}

Editor::~Editor() = default;

void Editor::Init(const glm::vec2& resolution, int gridWidth, int gridHeight)
{
    this->resolution = resolution;
    designGridBottomLeft = glm::vec2(0, 0);
    designGridWidth = gridWidth;
    designGridHeight = gridHeight;
	heldBlockType = BlockID::NONE;
	startGamePressed = false;
	currentBlocks = 0;
    designGridData.resize(designGridHeight, std::vector<BlockID>(designGridWidth, BlockID::NONE));
}

void Editor::Update(float deltaTimeSeconds, const glm::vec2& mouseWorldPos)
{
    this->mouseWorldPos = mouseWorldPos;
}

UIElement Editor::GenerateUIElement(const std::string& name, glm::vec2& position, float width, float height, BlockID type, Mesh* mesh, bool visible, int numeber)
{
    UIElement element;
    element.name = name;
    element.position = position;
    element.width = width;
    element.height = height;
    element.type = type;
    element.mesh = mesh;
	element.visible = visible;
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
            designGridData[i][j] = BlockID::NONE;
            glm::vec3 pos(designGridBottomLeft.x + xOffset + j * xSpace,designGridBottomLeft.y + yOffset + i * ySpace, 0);
            std::string name = "designGrid_block_" + std::to_string(j) + "_" + std::to_string(i);

            Mesh* block = MeshFactory::CreateRectangle(name, pos, Colors::BLUE, width, height, true);
			UIElement element = GenerateUIElement(name, glm::vec2(pos.x, pos.y), width, height, BlockID::NONE, block, true, 0);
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
    borderMeshes.push_back(MeshFactory::CreateRectangle("bottom_border", glm::vec3(0, 0, 0), Colors::RED, width, borderThickness, true));
    borderMeshes.push_back(MeshFactory::CreateRectangle("top_border", glm::vec3(0, height - borderThickness, 0), Colors::RED, width, borderThickness, true));
    borderMeshes.push_back(MeshFactory::CreateRectangle("left_border", glm::vec3(0, 0, 0), Colors::RED, borderThickness, height, true));
    borderMeshes.push_back(MeshFactory::CreateRectangle("right_border", glm::vec3(width - borderThickness, 0, 0), Colors::RED, borderThickness, height, true));
    borderMeshes.push_back(MeshFactory::CreateRectangle("left_bar_border", glm::vec3(leftBarWidth, 0, 0), Colors::RED, borderThickness, height, true));

    return borderMeshes;
}

std::vector<UIElement> Editor::GenerateRemainingBlocksMeshes(float xOffset, float yOffset, float spaceBetweenCells, float width, float height)
{
	remainingBlocksMeshes.clear();

    float xSpace = width + spaceBetweenCells;

	// Generate remaining blocks
    for (int i = 0; i < MAX_BLOCKS; i++)
    {
        glm::vec3 pos(designGridBottomLeft.x + xOffset + i * xSpace, designGridBottomLeft.y + yOffset, 0);
        std::string name = "green_block_" + std::to_string(i);

        Mesh* block = MeshFactory::CreateRectangle(name, pos, Colors::GREEN, width, height, true);
		UIElement element = GenerateUIElement(name, glm::vec2(pos.x, pos.y), width, height, BlockID::REMAINING_BLOCK, block, true, i + 1);
        remainingBlocksMeshes.push_back(element);
    }

    float buttonX = designGridBottomLeft.x + xOffset + 14 * xSpace;
    float buttonY = designGridBottomLeft.y + yOffset;

	// Generate start button
    Mesh* startButton = MeshFactory::CreateStartButton("start_button", glm::vec3(buttonX, buttonY, 0), Colors::GREEN, width, height, true);
	UIElement startButtonElement = GenerateUIElement("start_button", glm::vec2(buttonX, buttonY), width, height, BlockID::START_BUTTON, startButton, true, 0);
    remainingBlocksMeshes.push_back(startButtonElement);

    return remainingBlocksMeshes;
}

UIElement Editor::GenerateSolidBlock(float xOffset, float yOffset, float width, float height)
{
    glm::vec3 pos(designGridBottomLeft.x + xOffset, designGridBottomLeft.y + yOffset, 0);
    std::string name = "Solid_block";
    Mesh* mesh = MeshFactory::CreateRectangle(name, pos, Colors::GRAY, width, height, true);
    solidBlock = GenerateUIElement(name, glm::vec2(pos.x, pos.y), width, height, BlockID::SOLID_BLOCK, mesh, true, 0);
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
        draggedBlock->position = mousePos - glm::vec2(draggedBlock->width / 2, draggedBlock->height / 2);
        draggedBlock->mesh = MeshFactory::CreateRectangle("dragged_solid_block_", glm::vec3(draggedBlock->position.x, draggedBlock->position.y, 0), Colors::GRAY, draggedBlock->width, draggedBlock->height, true);
        isDraggingSolidBlock = true;
    }
}

void Editor::DragSolidBlock(const glm::vec2& mousePos)
{
    if (isDraggingSolidBlock && draggedBlock)
    {
        draggedBlock->position = mousePos - glm::vec2(draggedBlock->width / 2, draggedBlock->height / 2);
    }
}

void Editor::ReleaseSolidBlock(const glm::vec2& mousePos)
{
    if (!isDraggingSolidBlock || !draggedBlock) return;

	// check collision with design grid cells
    UIElement* element = GetElementUnderMouse(mousePos);
    if (element && element->type == NONE && currentBlocks < MAX_BLOCKS)
    {
        draggedBlock->position = element->position;
        designGridMeshes.push_back(*draggedBlock);
        remainingBlocksMeshes[MAX_BLOCKS - currentBlocks - 1].visible = false;
        currentBlocks++;
	}

    delete draggedBlock;
    draggedBlock = nullptr;
    isDraggingSolidBlock = false;
}

void Editor::OnWindowResize(const glm::vec2& newResolution)
{
    resolution = newResolution;
}

bool Editor::IsGameStarting() const
{
    return startGamePressed;
}


bool Editor::CheckCollision(const UIElement& target, const UIElement& other) const
{
    glm::vec2 targetCenter = target.position + glm::vec2(target.width / 2.0f, target.height / 2.0f);

    bool insideX = targetCenter.x >= other.position.x && targetCenter.x <= (other.position.x + other.width);
    bool insideY = targetCenter.y >= other.position.y && targetCenter.y <= (other.position.y + other.height);

    return insideX && insideY;
}

UIElement* Editor::GetElementUnderMouse(const glm::vec2& mousePos)
{
	// check in designGridMeshes
    for (auto& element : designGridMeshes) {
        bool insideX = mousePos.x >= element.position.x && mousePos.x <= (element.position.x + element.width);
        bool insideY = mousePos.y >= element.position.y && mousePos.y <= (element.position.y + element.height);
        if (insideX && insideY && element.type != SOLID_BLOCK_IN_GRID)
        {
            return &element;
        }
    }

    // check in remainingBlocksMeshes
    for (auto& element : remainingBlocksMeshes) {
        bool insideX = mousePos.x >= element.position.x && mousePos.x <= (element.position.x + element.width);
        bool insideY = mousePos.y >= element.position.y && mousePos.y <= (element.position.y + element.height);
        if (insideX && insideY && element.type == START_BUTTON)
        {
            return &element;
        }
    }

    bool insideX = mousePos.x >= solidBlock.position.x && mousePos.x <= (solidBlock.position.x + solidBlock.width);
    bool insideY = mousePos.y >= solidBlock.position.y && mousePos.y <= (solidBlock.position.y + solidBlock.height);
    if (insideX && insideY)
    {
        return &solidBlock;
    }

    return nullptr;
}


glm::ivec2 Editor::GetGridCellFromPos(const glm::vec2& worldPos) const
{
    /*glm::vec2 localPos = worldPos - designGridBottomLeft;
    int x = static_cast<int>(localPos.x / designGridCellSize);
    int y = static_cast<int>(localPos.y / designGridCellSize);
    return glm::ivec2(x, y);*/
	return glm::ivec2(-1, -1);
}
