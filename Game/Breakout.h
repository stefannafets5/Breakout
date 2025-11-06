#pragma once

#include "components/simple_scene.h"
#include "lab_m1/Breakout/Game/Editor.h"
#include "components/text_renderer.h"


namespace breakout
{
    enum MeshesID
    {
        MESH_BORDER = 0,
        MESH_DESIGN_GRID = 1,
		MESH_REMAINING_BLOCKS = 2,
		MESH_SOLID_BLOCK = 3,
		MESH_DRAGGED_BLOCK = 5,
        MESH_GAME_OBJECTS = 6
	};

    enum GameBlockID
    {
        BALL = 0,
        PLAYER = 1,
		ORANGE_BRICK = 2,
		PURPLE_BRICK = 3,
		YELLOW_BRICK = 4,
		GRAY_BRICK = 5,
		BLUE_BRICK = 6,
    };

    struct GameUIElement
    {
        Mesh* mesh;
        glm::vec2 position;
        float width;
        float height;
        GameBlockID type;
        bool visible = true;
        glm::ivec2 matrixPos = glm::ivec2(-1, -1);
    };

    struct AABB {
        glm::vec2 min;
        glm::vec2 max;
    };

    class Breakout : public gfxc::SimpleScene
    {
    public:

        Breakout();
        ~Breakout();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void OnKeyPress(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnWindowResize(int width, int height) override;

        void RenderEditorScene(MeshesID id, bool startEnabled);
        std::vector<GameUIElement> GenerateBricksGrid(float xOffset, float yOffset, float spaceBetweenCells, float width, float height, int gridWidth, int gridHeight, glm::vec3 color);
        GameUIElement GenerateGameUIElement(glm::vec2& position, float width, float height, GameBlockID type, Mesh* mesh, bool visible, glm::ivec2& matrixPos);
        GameUIElement GeneratePlayer(bool center, glm::vec2 bottomLeft);
        GameUIElement GenerateBall(bool center, glm::vec2 bottomLeft);
        bool CheckBrickCollision(GameUIElement brick, glm::vec2 newBallPos);
		bool CheckAllBricksCollisions(glm::vec2 newBallPos);
        //GameUIElement CheckBallColision();
        void MoveBall(bool start, float time);
        void RenderGameScene(GameBlockID id);
        void StartGame();
        void PlayerLostLife();
		bool CheckPlayerCollision(glm::vec2 newBallPos);

		gfxc::TextRenderer* textRenderer;
		
        std::unique_ptr<Editor> editor; // pointer to editor
        std::vector<GameUIElement> orangeBricks;
        std::vector<GameUIElement> yellowBricks;
        std::vector<GameUIElement> purpleBricks;
        std::vector<GameUIElement> blueBricks;
        std::vector<GameUIElement> grayBricks;
        GameUIElement player;
        GameUIElement ball;
        bool canStartGame = false;
        bool gameStarted = false;
		bool spacePressed = false;
        int payerLives = 3;
        int score = 0;
		int playerSpeed = 10;
        int playerShipBlockWidth = 20;
		AABB playerBox, ballBox;
        glm::vec2 ballDirection = glm::vec2(0.0f);
        float ballSpeed = 300.0f;
    };
}

