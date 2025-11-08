#pragma once

#include "components/simple_scene.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <memory>

namespace breakout
{
    static int MAX_BLOCKS = 14;

    enum BlockID
    {
        NONE = 0,
        SOLID_BLOCK = 1,
        SOLID_BLOCK_IN_GRID = 2,
        START_BUTTON = 3,
        REMAINING_BLOCK = 4
    };

    enum UpgradeID
    {
		NO_UPGRADE = 0,
        DOUBLE_DAMAGE = 1,
        EXTRA_LIFE = 2,
		EXTRA_BLOCK = 3,
	};

    struct UIElement
    {
		Mesh* mesh;
        std::string name;
        glm::vec2 position;
        float width;
        float height;
		BlockID type;
		bool visible = true;
        int number = 0;
        glm::ivec2 matrixPos = glm::ivec2(-1, -1);
    };

    class Editor
    {
    public:
        Editor();
        ~Editor();

        void Init(const glm::vec2& resolution, int designGridWidth, int designGridHeight);
        UIElement GenerateUIElement(const std::string& name, glm::vec2& position, float width, float height, BlockID type,  Mesh* mesh, bool visible, int number, glm::ivec2& matrixPos);
        UIElement GenerateSolidBlock(float xOffset, float yOffset, float width, float height);
        std::vector<UIElement> GenerateDesignGridMeshes(float xOffset, float yOffset, float spaceBetweenCells, float width, float height);
        std::vector<UIElement> GenerateRemainingBlocksMeshes(float xOffset, float yOffset, float spaceBetweenCells, float width, float height);
        std::vector<Mesh*> GenerateBorderMeshes(float leftBarWidth, float borderThickness, glm::ivec2 resolution);
        void StartDraggingSolidBlock(const glm::vec2& mousePos);
        void DragSolidBlock(const glm::vec2& mousePos);
        void ReleaseSolidBlock(const glm::vec2& mousePos);
        void RemoveSolidBlock(const glm::vec2& mousePos);
        bool CheckStartButtonClicked(const glm::vec2& mousePos);
        UpgradeID GetUpgradeButtonUnderMouse(const glm::vec2& mousePos);
        bool CheckBlocksConnection();
        std::vector<UIElement> designGridMeshes;
        std::vector<UIElement> remainingBlocksMeshes;
        std::vector<Mesh*> borderMeshes;
        UIElement solidBlock;
        UIElement* draggedBlock = nullptr;
        bool isDraggingSolidBlock = false;
        int currentMaxBlocks = 5;
        std::vector<std::vector<bool>> designedShip;

    private:

        UIElement* GetElementUnderMouse(const glm::vec2& mousePos);

    private:
        int designGridWidth, designGridHeight;
        glm::vec2 designGridBottomLeft;

        BlockID heldBlockType;
        glm::vec2 mouseWorldPos;
        glm::vec2 resolution;
        int currentBlocks;
        bool canStartGame = true;
    };
}
