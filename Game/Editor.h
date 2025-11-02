#pragma once

#include "components/simple_scene.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <memory>

namespace breakout
{
    static int MAX_BLOCKS = 10;

    enum BlockID
    {
        NONE = 0,
        SOLID_BLOCK = 1,
        SOLID_BLOCK_IN_GRID = 2,
        START_BUTTON = 3,
        REMAINING_BLOCK = 4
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
    };

    class Editor
    {
    public:
        Editor();
        ~Editor();

        void Init(const glm::vec2& resolution, int designGridWidth, int designGridHeight);
        void Update(float deltaTimeSeconds, const glm::vec2& mouseWorldPos);
        void OnMouseMove(const glm::vec2& mouseWorldPos);
        void OnMouseBtnPress(const glm::vec2& mouseWorldPos, int button);
        void OnMouseBtnRelease(int button);
        void OnWindowResize(const glm::vec2& newResolution);
        bool IsGameStarting() const;
        UIElement GenerateUIElement(const std::string& name, glm::vec2& position, float width, float height, BlockID type,  Mesh* mesh, bool visible, int number);
        UIElement GenerateSolidBlock(float xOffset, float yOffset, float width, float height);
        std::vector<UIElement> GenerateDesignGridMeshes(float xOffset, float yOffset, float spaceBetweenCells, float width, float height);
        std::vector<UIElement> GenerateRemainingBlocksMeshes(float xOffset, float yOffset, float spaceBetweenCells, float width, float height);
        std::vector<Mesh*> GenerateBorderMeshes(float leftBarWidth, float borderThickness, glm::ivec2 resolution);
        void StartDraggingSolidBlock(const glm::vec2& mousePos);
        void DragSolidBlock(const glm::vec2& mousePos);
        void ReleaseSolidBlock(const glm::vec2& mousePos);
        std::vector<UIElement> designGridMeshes;
        std::vector<UIElement> remainingBlocksMeshes;
        std::vector<Mesh*> borderMeshes;
        UIElement solidBlock;
        UIElement* draggedBlock = nullptr;
        bool isDraggingSolidBlock = false;

    private:

        glm::ivec2 GetGridCellFromPos(const glm::vec2& worldPos) const;
        bool CheckCollision(const UIElement& target, const UIElement& other) const;
        UIElement* GetElementUnderMouse(const glm::vec2& mousePos);

    private:
        std::vector<std::vector<BlockID>> designGridData;
        int designGridWidth, designGridHeight;
        glm::vec2 designGridBottomLeft;

        BlockID heldBlockType;
        glm::vec2 mouseWorldPos;
        glm::vec2 resolution;
        int currentBlocks;

        bool startGamePressed;
    };
}
