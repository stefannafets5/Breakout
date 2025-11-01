#pragma once

#include "components/simple_scene.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <memory>

namespace breakout
{
    struct UIElement
    {
        std::string meshName;
        glm::vec2 position;
        float size;
        int type;
    };
    enum BlockID
    {
        NONE = 0,
        SOLID_BLOCK = 1,
	};

    class Editor
    {
    public:
        Editor();
        ~Editor();

        void Init(const glm::vec2& resolution);
        void Update(float deltaTimeSeconds, const glm::vec2& mouseWorldPos);
        void OnMouseMove(const glm::vec2& mouseWorldPos);
        void OnMouseBtnPress(const glm::vec2& mouseWorldPos, int button);
        void OnMouseBtnRelease(int button);
        void OnWindowResize(const glm::vec2& newResolution);
        bool IsGameStarting() const;
        std::vector<Mesh*> GenerateMeshes(float spaceBetweenCells, float cellSize);
        std::vector<Mesh*> editorMeshes;

    private:

        bool CheckCollision(const glm::vec2& center, float size, const glm::vec2& point) const;
        glm::ivec2 GetGridCellFromPos(const glm::vec2& worldPos) const;

    private:
        std::vector<std::vector<BlockID>> designGridData;
        int designGridWidth, designGridHeight;
        float designGridCellSize;
        glm::vec2 designGridBottomLeft;

        UIElement solidBlock;
        UIElement startButton;
        int maxBlocks;
        int currentBlocks;

        BlockID heldBlockType;
        glm::vec2 mouseWorldPos;

        float leftBarWidth;
        float topBarHeight;
        glm::vec2 resolution;

        bool startGamePressed;
    };
}
