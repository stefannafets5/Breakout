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
		TOP_BAR = 7,
    };

    struct GameUIElement
    {
        Mesh* mesh;
        glm::vec2 position;
        float width;
        float height;
        GameBlockID type;
        bool visible = true;
        bool isBreaking = false;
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
		bool doubleDamage = false;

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
        bool IsBrickInFront(GameUIElement currentBrick, GameBlockID currentBrickType);
        GameUIElement& GetBrickInBack(GameUIElement currentBrick, GameBlockID currentBrickType);
        bool CheckBrickCollision(GameUIElement brick, glm::vec2 newBallPos);
		bool CheckAllBricksCollisions(glm::vec2 newBallPos);
        bool BreakBrick(GameUIElement& brick, GameBlockID brickType);
        bool CheckPlayerCollision(glm::vec2 newBallPos);
		void CheckUpgrades(UpgradeID id);
        void MoveBall(bool start, float time);
        void IncreaseScore(GameBlockID brickType);
        void RenderGameScene(GameBlockID id);
		void ShakeCamera(float deltaTimeSeconds);
        void StartGame(bool keepInfo);
        void PlayerLostLife();

		gfxc::TextRenderer* textRenderer;
		gfxc::Camera* camera;
        Editor* editor;
        std::vector<GameUIElement> orangeBricks;
        std::vector<GameUIElement> yellowBricks;
        std::vector<GameUIElement> purpleBricks;
        std::vector<GameUIElement> blueBricks;
        std::vector<GameUIElement> grayBricks;
        GameUIElement player;
        GameUIElement ball;
        Mesh* topBar;
        bool canStartGame = false;
        bool gameStarted = false;
		bool gameOver = false;
		bool spacePressed = false;
		bool cameraShake = false;
		bool keepPlayerInfo = false;
		int remainingBricks = 72;
        int payerLives = 3;
        int score = 0;
		int playerSpeed = 5;
        int playerShipBlockWidth = 20;
		AABB playerBox, ballBox;
        glm::vec2 ballDirection = glm::vec2(0.0f);
        glm::vec2 originalCameraPos;
        float ballSpeed = 450.0f;
		float shakeTime = 0.0f;
    };
}

