#pragma once

#include "components/simple_scene.h"
#include "lab_m1/Breakout/Game/Editor.h"

namespace breakout
{
    enum GameState
    {
        EDITOR,
        GAME
    };
    enum MeshesID
    {
        MESH_BORDER = 0,
        MESH_DESIGN_GRID = 1,
		MESH_REMAINING_BLOCKS = 2,
		MESH_SOLID_BLOCK = 3,
		MESH_DRAGGED_BLOCK = 5,
        MESH_GAME_OBJECTS = 6
	};

    class Breakout : public gfxc::SimpleScene
    {
    public:

        Breakout();
        ~Breakout();

        void Init() override;
        void AddMeshFromEditor(Mesh* mesh)
        {
            AddMeshToList(mesh);
        }

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

        void RenderScene(MeshesID id, bool startEnabled);

        std::unique_ptr<Editor> editor; // pointer to editor
        GameState currentState;
        glm::vec2 mouseWorldPos;
		bool isit = true;

        void UpdateMouseWorldPosition(int mouseX, int mouseY);

        void StartGame();
        void InitGame();
        void UpdateGame(float deltaTimeSeconds);
        void RenderGame();
    };
}

