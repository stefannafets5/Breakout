#include "lab_m1/Breakout/Game/Breakout.h"
#include "lab_m1/Breakout/Game/MeshFactory.h"
#include "lab_m1/Breakout/Game/Colors.h"

#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <cmath>
#define _USE_MATH_DEFINES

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

	textRenderer = new gfxc::TextRenderer(PATH_JOIN(window->props.selfDir), resolution.x, resolution.y);
	textRenderer->Load(PATH_JOIN(window->props.selfDir, "assets", "fonts", "Hack-Bold.ttf"), 50);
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

void Breakout::RenderEditorScene(MeshesID id, bool startEnabled)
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

void Breakout::RenderGameScene(GameBlockID id)
{
    if (id == PLAYER)
    {
        RenderMesh2D(player.mesh, glm::mat3(1), Colors::GRAY);
	}
    else if (id == BALL)
    {
        RenderMesh2D(ball.mesh, glm::mat3(1), Colors::WHITE);
    }
    else if (id == PURPLE_BRICK)
    {
        for (auto brick : purpleBricks)
        {
            if (brick.visible)
            {
                RenderMesh2D(brick.mesh, glm::mat3(1), Colors::PURPLE);
            }
        }
    }
    else if (id == GRAY_BRICK)
    {
        for (auto brick : grayBricks)
        {
            if (brick.visible)
            {
                RenderMesh2D(brick.mesh, glm::mat3(1), Colors::GRAY);
            }
        }
	}
    else if (id == ORANGE_BRICK)
    {
        for (auto brick : orangeBricks)
        {
            if (brick.visible)
            {
                RenderMesh2D(brick.mesh, glm::mat3(1), Colors::ORANGE);
            }
        }
    }
    else if (id == YELLOW_BRICK)
    {
        for (auto brick : yellowBricks)
        {
            if (brick.visible)
            {
                RenderMesh2D(brick.mesh, glm::mat3(1), Colors::YELLOW);
            }
        }
    }
    else if (id == BLUE_BRICK)
    {
        for (auto brick : blueBricks)
        {
            if (brick.visible)
            {
                RenderMesh2D(brick.mesh, glm::mat3(1), Colors::BLUE);
            }
        }
	}
}

void Breakout::Update(float deltaTimeSeconds)
{
    glViewport(0, 0, window->props.resolution.x, window->props.resolution.y);
    if (gameStarted)
    {
		string scoreText = "Score: " + to_string(score);
		string livesText = "Lives: " + to_string(payerLives);
        textRenderer->RenderText(scoreText, 30, 20, 1, Colors::WHITE);
        textRenderer->RenderText(livesText, 1650, 20, 1, Colors::WHITE);
        RenderGameScene(PLAYER);
		RenderGameScene(BALL);
        RenderGameScene(PURPLE_BRICK);
		RenderGameScene(GRAY_BRICK);
        RenderGameScene(ORANGE_BRICK);
		RenderGameScene(YELLOW_BRICK);
		RenderGameScene(BLUE_BRICK);

		// move player and (maybe) ball and restrict within screen bounds
        if (window->KeyHold(GLFW_KEY_LEFT))
        {
            if (!spacePressed)
            {
				ball = GenerateBall(false, glm::vec2(max(0.0f, ballBox.min.x - playerSpeed), ballBox.min.y));
            }
            player = GeneratePlayer(false, glm::vec2(max(0.0f, playerBox.min.x - playerSpeed), 50));
        }
        else if (window->KeyHold(GLFW_KEY_RIGHT)) 
        {
            if (!spacePressed)
            {
                ball = GenerateBall(false, glm::vec2(min(1920.0f - ballBox.max.x + ballBox.min.x, ballBox.min.x + playerSpeed), ballBox.min.y));
            }
            player = GeneratePlayer(false, glm::vec2(min(1920.0f - playerBox.max.x + playerBox.min.x, playerBox.min.x + playerSpeed), 50));
        }
        if (spacePressed)
        {
			MoveBall(true, deltaTimeSeconds);
		}
	}
    else
    {
        RenderEditorScene(MESH_BORDER, false);
        RenderEditorScene(MESH_DESIGN_GRID, false);
        RenderEditorScene(MESH_SOLID_BLOCK, false);
        RenderEditorScene(MESH_DRAGGED_BLOCK, false);
        canStartGame = editor->CheckBlocksConnection();
        RenderEditorScene(MESH_REMAINING_BLOCKS, canStartGame);
    }
}

std::vector<GameUIElement> Breakout::GenerateBricksGrid(float xOffset, float yOffset, float spaceBetweenCells, float width, float height, int gridWidth, int gridHeight, glm::vec3 color)
{
    std::vector<GameUIElement> bricks;
    float xSpace = width + spaceBetweenCells;
    float ySpace = height + spaceBetweenCells;

    for (int i = 0; i < gridHeight; i++)
    {
        for (int j = 0; j < gridWidth; j++)
        {
            GameBlockID blockID = GameBlockID::BLUE_BRICK;
            int z = 0;
            if (color == Colors::BLUE)        { blockID = GameBlockID::BLUE_BRICK;   z = 0; }
            else if (color == Colors::YELLOW) { blockID = GameBlockID::YELLOW_BRICK; z = 1; }
            else if (color == Colors::ORANGE) { blockID = GameBlockID::ORANGE_BRICK; z = 3; }
            else if (color == Colors::GRAY)   { blockID = GameBlockID::GRAY_BRICK;   z = 4; }
            else if (color == Colors::PURPLE) { blockID = GameBlockID::PURPLE_BRICK; z = 5; }

            glm::vec3 pos(xOffset + j * xSpace, yOffset + i * ySpace, z);
            std::string name = "brick_" + std::to_string(j) + "_" + std::to_string(i);

            Mesh* block = MeshFactory::CreateRectangle(name, pos, color, width, height);
            GameUIElement element = GenerateGameUIElement(glm::vec2(pos.x, pos.y), width, height, blockID, block, true, glm::ivec2(i, j));
            bricks.push_back(element);
        }
    }
    return bricks;
}

GameUIElement Breakout::GenerateGameUIElement(glm::vec2& position, float width, float height, GameBlockID type, Mesh* mesh, bool visible, glm::ivec2& matrixPos)
{
    GameUIElement element;
    element.position = position;
    element.width = width;
    element.height = height;
    element.type = type;
    element.mesh = mesh;
    element.visible = visible;
    element.matrixPos = matrixPos;
    return element;
}

void Breakout::StartGame()
{
    gameStarted = true;
	spacePressed = false;
    payerLives = 3;
    score = 0;
    // DE PUS INAPOI 12 DIN FIECARE
	player = GeneratePlayer(true, glm::vec2(0, 0));
	ball = GenerateBall(true, glm::vec2(0, 0));
    purpleBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 8, 6, Colors::PURPLE);
    grayBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 9, 6, Colors::GRAY);
	orangeBricks = GenerateBricksGrid(0.0f, 500.0f,2.0f, 158.1f, 80.0f, 10, 6, Colors::ORANGE);
	yellowBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 11, 6, Colors::YELLOW);
	blueBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 12, 6, Colors::BLUE);
}

GameUIElement Breakout::GeneratePlayer(bool center, glm::vec2 botLeft)
{
    float blockWidth = 20.0f;
    float blockHeight = 20.0f;

    int rows = (int)editor->designedShip.size();
    int cols = (int)editor->designedShip[0].size();

	// find edges of designed ship
    int minRow = rows, maxRow = -1, minCol = cols, maxCol = -1;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (editor->designedShip[i][j])
            {
                if (i < minRow) minRow = i;
                if (i > maxRow) maxRow = i;
                if (j < minCol) minCol = j;
                if (j > maxCol) maxCol = j;
            }
        }
    }

    int playerShipWidth = (maxCol - minCol + 1);
    int playerShipHeight = (maxRow - minRow + 1);

    float shipPixelWidth = playerShipWidth * blockWidth;
    float shipPixelHeight = playerShipHeight * blockHeight;

    if (center)
    {
        float screenCenterX = window->props.resolution.x / 2.0f;
        float shipCenterOffset = shipPixelWidth / 2.0f;
        botLeft = glm::vec2(screenCenterX - shipCenterOffset, 50.0f);
    }
    else if (botLeft == glm::vec2(0, 0))
    {
        botLeft = glm::vec2(810, 50);
    }

    playerBox.min = botLeft;
    playerBox.max = botLeft + glm::vec2(shipPixelWidth, shipPixelHeight);

    std::string name = "player_ship";
    Mesh* playerMesh = MeshFactory::CreateRectangle(name, glm::vec3(botLeft.x, botLeft.y, 0.0f), Colors::GRAY, shipPixelWidth, shipPixelHeight);
    player = GenerateGameUIElement(botLeft, shipPixelWidth, shipPixelHeight, GameBlockID::PLAYER, playerMesh, true, glm::ivec2(0, 0));
    return player;
}

GameUIElement Breakout::GenerateBall(bool center, glm::vec2 bottomLeft)
{
    float ballRadius = 10.0f;

    if (center)
    {
        glm::vec2 playerCenter = (playerBox.min + playerBox.max) * 0.5f;
        bottomLeft = glm::vec2(playerCenter.x - ballRadius, playerBox.max.y + 2.0f);
    }

    Mesh* ballMesh = MeshFactory::CreateCircle("ball", glm::vec3(bottomLeft, 0), Colors::WHITE, ballRadius, 40);
    GameUIElement ball = GenerateGameUIElement(bottomLeft, ballRadius * 2.0f, ballRadius * 2.0f, GameBlockID::BALL, ballMesh, true, glm::ivec2(0, 0));

    ballBox.min = bottomLeft;
    ballBox.max = bottomLeft + glm::vec2(ballRadius * 2.0f);

    return ball;
}

void Breakout::MoveBall(bool start, float time)
{
    glm::vec2 newPos = ball.position + ballDirection * time;

	// check for window bounds, bricks and player collisions
    if (newPos.x <= 0.0f || newPos.x + ball.width >= 1920.0f)
    {
        ballDirection.x *= -1;
    }
    else if (newPos.y + ball.height >= 1080.0f)
    {
        ballDirection.y *= -1;
    }
    else if (newPos.y <= 0.0f)
    {
        PlayerLostLife();
        return;
    }
    else if (CheckAllBricksCollisions(newPos) || CheckPlayerCollision(newPos))
    {
        return;
	}

    ball = GenerateBall(false, newPos);
}

bool Breakout::CheckPlayerCollision(glm::vec2 newBallPos)
{
    if (newBallPos.x + ball.width > playerBox.min.x && newBallPos.x < playerBox.max.x &&
        newBallPos.y + ball.height > playerBox.min.y && newBallPos.y < playerBox.max.y)
    {
        float unghi = (((newBallPos.x + ball.width / 2) - (playerBox.max.x - (playerBox.max.x - playerBox.min.x) / 2)) / ((playerBox.max.x - playerBox.min.x) / 2));

        ballDirection.x = ballSpeed * sin(unghi);
        ballDirection.y = ballSpeed * cos(unghi);

        return true;
    }
    return false;
}

bool Breakout::CheckAllBricksCollisions(glm::vec2 newBallPos)
{
    std::vector<std::vector<GameUIElement>*> allBricks = { &purpleBricks, &grayBricks, &orangeBricks, &yellowBricks, &blueBricks };
    for (auto brickSet : allBricks)
    {
        for (auto& brick : *brickSet)
        {
            if (brick.visible)
            {
                if (CheckBrickCollision(brick, newBallPos))
                {
                    brick.visible = false;
					return true;
                }
            }
        }
    }
    return false;
}

bool Breakout::CheckBrickCollision(GameUIElement brick, glm::vec2 newBallPos)
{
    bool intersectX = (newBallPos.x + ball.width > brick.position.x) && (newBallPos.x < brick.position.x + brick.width);
    bool intersectY = (newBallPos.y + ball.height > brick.position.y) && (newBallPos.y < brick.position.y + brick.height);

    if (intersectX && intersectY) {
        score++;
        float minPenX = std::min(newBallPos.x + ball.width - brick.position.x, brick.position.x + brick.width - newBallPos.x);
        float minPenY = std::min(brick.position.y + brick.height - newBallPos.y, newBallPos.y + ball.height - brick.position.y);
        if (minPenX < minPenY)
        {
            ballDirection.x *= -1;
        }
        else
        {
            ballDirection.y *= -1;
        }
		return true;
    }
	return false;
}

void Breakout::PlayerLostLife()
{
    payerLives--;
	spacePressed = false;
    if (payerLives > 0)
    {
        player = GeneratePlayer(true, glm::vec2(0, 0));
		ball = GenerateBall(true, glm::vec2(0, 0));
    }
    else
    {
		// DE IMPLEMENTAT GAME OVER
    }
}

void Breakout::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_SPACE && gameStarted)
    {
		// launch the ball on a random direction on 45 degree angle
        spacePressed = true;
        int dir = (rand() % 2 == 0) ? 1 : -1;
        ballDirection.x = dir * ballSpeed * cos(glm::radians(45.0f));
        ballDirection.y = ballSpeed * sin(glm::radians(45.0f));
    }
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
        if (editor->CheckStartButtonClicked(glm::vec2(mouseX, mouseY)) && canStartGame)
        {
			gameStarted = true;
            StartGame();
        }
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

void Breakout::OnWindowResize(int width, int height)
{
    glViewport(0, 0, width, height);
}
