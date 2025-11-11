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
    camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

	textRenderer = new gfxc::TextRenderer(PATH_JOIN(window->props.selfDir), resolution.x, resolution.y);
	textRenderer->Load(PATH_JOIN(window->props.selfDir, "assets", "fonts", "Hack-Bold.ttf"), 50);
    editor = new Editor();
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
		RenderMesh2D(editor->backgroundMesh, glm::mat3(1), Colors::BLUE_BLACK);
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
    if (id == TOP_BAR)
    {
        RenderMesh2D(editor->backgroundMesh, glm::mat3(1), Colors::BLUE_BLACK);
        RenderMesh2D(topBar, glm::mat3(1), Colors::DARK_GRAY);
	}
    else if (id == PLAYER)
    {
        RenderMesh2D(player.mesh, glm::mat3(1), Colors::GRAY);
	}
    else if (id == BALL)
    {
        RenderMesh2D(ball.mesh, glm::mat3(1), Colors::WHITE);
    }
    else if (id == PURPLE_BRICK)
    {
        for (auto& brick : purpleBricks)
        {
            if (BreakBrick(brick, PURPLE_BRICK)) {
                brick.isBreaking = false;
                brick.visible = false;
            }
            if (brick.visible)
            {
                RenderMesh2D(brick.mesh, glm::mat3(1), Colors::PURPLE);
            }
        }
    }
    else if (id == GRAY_BRICK)
    {
        for (auto& brick : grayBricks)
        {
            if (BreakBrick(brick, GRAY_BRICK)) {
                brick.isBreaking = false;
				brick.visible = false;
            }
            if (brick.visible)
            {
                RenderMesh2D(brick.mesh, glm::mat3(1), Colors::GRAY);
            }
        }
	}
    else if (id == ORANGE_BRICK)
    {
        for (auto& brick : orangeBricks)
        {
            if (BreakBrick(brick, ORANGE_BRICK)) {
                brick.isBreaking = false;
                brick.visible = false;
            }
            if (brick.visible)
            {
                RenderMesh2D(brick.mesh, glm::mat3(1), Colors::ORANGE);
            }
        }
    }
    else if (id == YELLOW_BRICK)
    {
        for (auto& brick : yellowBricks)
        {
            if (BreakBrick(brick, YELLOW_BRICK)) {
                brick.isBreaking = false;
                brick.visible = false;
            }
            if (brick.visible)
            {
                RenderMesh2D(brick.mesh, glm::mat3(1), Colors::YELLOW);
            }
        }
    }
    else if (id == BLUE_BRICK)
    {
        for (auto& brick : blueBricks)
        {
            if (BreakBrick(brick, BLUE_BRICK)) {
	    	    brick.isBreaking = false;
                brick.visible = false;
            }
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
    if (remainingBricks <= 0)
    {
        // player wins
        string message1 = "You Win!";
        string message2 = "Your score:" + to_string(score);
        glm::vec3 pos = glm::vec3(0.0f, 0.0f, 10.0f);
        Mesh* overlay = MeshFactory::CreateRectangle("overlay", pos, Colors::BLUE_BLACK, window->props.resolution.x, window->props.resolution.y);
        RenderMesh2D(overlay, glm::mat3(1), Colors::BLUE_BLACK);
        glDisable(GL_DEPTH_TEST);
        textRenderer->RenderText(message1, window->props.resolution.x / 2 - 240, window->props.resolution.y / 2 - 200, 2, Colors::LIGHT_GRAY);
        textRenderer->RenderText(message2, window->props.resolution.x / 2 - 430, window->props.resolution.y / 2 - 100, 2, Colors::LIGHT_GRAY);
        glEnable(GL_DEPTH_TEST);
    }
    else
    {
        if (gameStarted)
        {
            string scoreText = "Score: " + to_string(score);
            string livesText = "Lives: " + to_string(payerLives);
            string bricksText = "Bricks left: " + to_string(remainingBricks);
            // disable and enable depth in order to render text on top of the topbar
            glDisable(GL_DEPTH_TEST);
            RenderGameScene(TOP_BAR);
            glEnable(GL_DEPTH_TEST);
            textRenderer->RenderText(scoreText, 30, 20, 1, Colors::WHITE);
            textRenderer->RenderText(livesText, 1650, 20, 1, Colors::WHITE);
            textRenderer->RenderText(bricksText, 700, 20, 1, Colors::WHITE);
            RenderGameScene(PLAYER);
            RenderGameScene(BALL);
            RenderGameScene(PURPLE_BRICK);
            RenderGameScene(GRAY_BRICK);
            RenderGameScene(ORANGE_BRICK);
            RenderGameScene(YELLOW_BRICK);
            RenderGameScene(BLUE_BRICK);

            // move player and (maybe) ball and restrict within screen bounds
            if (window->KeyHold(GLFW_KEY_LEFT) && !gameOver)
            {
                if (!spacePressed)
                {
                    ball = GenerateBall(false, glm::vec2(max(0.0f, ballBox.min.x - playerSpeed), ballBox.min.y));
                }
                player = GeneratePlayer(false, glm::vec2(max(0.0f, playerBox.min.x - playerSpeed), 50));
            }
            else if (window->KeyHold(GLFW_KEY_RIGHT) && !gameOver)
            {
                if (!spacePressed)
                {
                    ball = GenerateBall(false, glm::vec2(min(1920.0f - ballBox.max.x + ballBox.min.x, ballBox.min.x + playerSpeed), ballBox.min.y));
                }
                player = GeneratePlayer(false, glm::vec2(min(1920.0f - playerBox.max.x + playerBox.min.x, playerBox.min.x + playerSpeed), 50));
            }
            if (spacePressed && !gameOver)
            {
                MoveBall(true, deltaTimeSeconds);
            }
            ShakeCamera(deltaTimeSeconds);
        }
        else if (!gameStarted)
        {
            RenderEditorScene(MESH_BORDER, false);
            RenderEditorScene(MESH_DESIGN_GRID, false);
            RenderEditorScene(MESH_SOLID_BLOCK, false);
            RenderEditorScene(MESH_DRAGGED_BLOCK, false);
            canStartGame = editor->CheckBlocksConnection();
            RenderEditorScene(MESH_REMAINING_BLOCKS, canStartGame);
            string message1 = "Score: " + to_string(score);;
            string message2 = "Double Damage";
            string message3 = "1 X Solid Block";
            string message4 = "1 X Life";
            string message5 = "Cost: ";
            glDisable(GL_DEPTH_TEST);
            textRenderer->RenderText(message1, 125, 75, 1, Colors::LIGHT_GRAY);
            textRenderer->RenderText(message2, 75, 225, 1, Colors::LIGHT_GRAY);
            textRenderer->RenderText(message5 + "500", 125, 300, 1, Colors::LIGHT_GRAY);
            textRenderer->RenderText(message3, 25, 725, 1, Colors::LIGHT_GRAY);
            textRenderer->RenderText(message5 + "100", 125, 800, 1, Colors::LIGHT_GRAY);
            textRenderer->RenderText(message4, 100, 925, 1, Colors::LIGHT_GRAY);
            textRenderer->RenderText(message5 + "400", 125, 1000, 1, Colors::LIGHT_GRAY);
            glEnable(GL_DEPTH_TEST);
        }
        if (gameOver)
        {
            string message1 = "Game Over!";
            string message2 = "Your score : " + to_string(score);
            string message3 = "Press R to restart";
            glm::vec3 pos = glm::vec3(0.0f, 0.0f, 10.0f);
            Mesh* overlay = MeshFactory::CreateRectangle("overlay", pos, Colors::BLUE_BLACK, window->props.resolution.x, window->props.resolution.y);
            RenderMesh2D(overlay, glm::mat3(1), Colors::BLUE_BLACK);
            glDisable(GL_DEPTH_TEST);
            textRenderer->RenderText(message1, window->props.resolution.x / 2 - 300, window->props.resolution.y / 2 - 200, 2, Colors::LIGHT_GRAY);
            textRenderer->RenderText(message2, window->props.resolution.x / 2 - 430, window->props.resolution.y / 2 - 100, 2, Colors::LIGHT_GRAY);
            textRenderer->RenderText(message3, window->props.resolution.x / 2 - 550, window->props.resolution.y / 2, 2, Colors::LIGHT_GRAY);
            glEnable(GL_DEPTH_TEST);
        }
    }
    
}

void Breakout::StartGame(bool keepInfo)
{
    if (!keepInfo)
    {
        remainingBricks = 72;
        payerLives = 1;
        score = 0;
        doubleDamage = false;
        editor->currentMaxBlocks = 5;
        purpleBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 12, 6, Colors::PURPLE);
        grayBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 12, 6, Colors::GRAY);
        orangeBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 12, 6, Colors::ORANGE);
        yellowBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 12, 6, Colors::YELLOW);
        blueBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 12, 6, Colors::BLUE);
	}
    gameStarted = true;
    gameOver = false;
	spacePressed = false;
    keepPlayerInfo = false;
	player = GeneratePlayer(true, glm::vec2(0, 0));
	ball = GenerateBall(true, glm::vec2(0, 0));
    glm::vec3 pos = glm::vec3(0.0f, window->props.resolution.y - 75.0f, 0.0f);
    topBar = MeshFactory::CreateRectangle("top_bar", pos, Colors::DARK_GRAY, window->props.resolution.x, 75.0f);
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
            if (color == Colors::BLUE) { blockID = GameBlockID::BLUE_BRICK;   z = 0; }
            else if (color == Colors::YELLOW) { blockID = GameBlockID::YELLOW_BRICK; z = 1; }
            else if (color == Colors::ORANGE) { blockID = GameBlockID::ORANGE_BRICK; z = 3; }
            else if (color == Colors::GRAY) { blockID = GameBlockID::GRAY_BRICK;   z = 4; }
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

GameUIElement Breakout::GeneratePlayer(bool center, glm::vec2 botLeft)
{
    float blockWidth = 30.0f;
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
    if (newPos.x <= 0.0f || newPos.x + ball.width >= window->props.resolution.x)
    {
        ballDirection.x *= -1;
    }
    else if (newPos.y + ball.height >= window->props.resolution.y - 75.0f)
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
    bool intersectX = (newBallPos.x + ball.width > playerBox.min.x) && (newBallPos.x < playerBox.max.x);
    bool intersectY = (newBallPos.y + ball.height > playerBox.min.y) && (newBallPos.y < playerBox.max.y);

    if (intersectX && intersectY)
    {
        float minPenX = std::min(newBallPos.x + ball.width - playerBox.min.x, playerBox.max.x - newBallPos.x);
        float minPenY = std::min(playerBox.max.y - newBallPos.y, newBallPos.y + ball.height - playerBox.min.y);

        if (minPenX < minPenY) {
            ballDirection.x *= -1;
			return true;
        }
        else
        {
            float unghi = (((newBallPos.x + ball.width / 2) - (playerBox.max.x - (playerBox.max.x - playerBox.min.x) / 2)) / ((playerBox.max.x - playerBox.min.x) / 2));

            ballDirection.x = ballSpeed * sin(unghi);
            ballDirection.y = ballSpeed * cos(unghi);

            return true;
        }
    }
    return false;
}

bool Breakout::CheckAllBricksCollisions(glm::vec2 newBallPos)
{
    std::vector<std::vector<GameUIElement>*> allBricks = { &purpleBricks, &grayBricks, &orangeBricks, &yellowBricks, &blueBricks };
    for (auto brickSet : allBricks)
    {
		GameBlockID type = (*brickSet)[0].type;
        for (auto& brick : *brickSet)
        {
            if (brick.visible)
            {
                if (CheckBrickCollision(brick, newBallPos))
                {
                    if(doubleDamage && type != BLUE_BRICK)
                    {
                        GameUIElement& backBrick = GetBrickInBack(brick, type);
                        if (!IsBrickInFront(brick, type) && backBrick.visible)
                        {
                            if (type == BLUE_BRICK)
                            {
                                remainingBricks--;
                            }
							backBrick.isBreaking = true;
							IncreaseScore(backBrick.type);
                        }
					}
                    if (type == BLUE_BRICK)
                    {
                        remainingBricks--;
					}
                    brick.isBreaking = true;
					IncreaseScore(type);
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

bool Breakout::IsBrickInFront(GameUIElement currentBrick, GameBlockID currentBrickType)
{
    std::vector<GameUIElement>* brickSet;
    if (currentBrickType == PURPLE_BRICK)
    {
        return false;
    }
	else if (currentBrickType == GRAY_BRICK)
    {
        brickSet = &purpleBricks;
    }
    else if (currentBrickType == ORANGE_BRICK)
    {
        brickSet = &grayBricks;
    }
    else if (currentBrickType == YELLOW_BRICK)
    {
        brickSet = &orangeBricks;
    }
	else if (currentBrickType == BLUE_BRICK)
    {
        brickSet = &yellowBricks;
    }
    for (auto& brick : *brickSet)
    {
        if (brick.matrixPos == currentBrick.matrixPos)
        {
            return brick.visible;
        }
    }
	return false;
}

GameUIElement& Breakout::GetBrickInBack(GameUIElement currentBrick, GameBlockID currentBrickType)
{
    std::vector<GameUIElement>* brickSet;
    GameUIElement tmp = GameUIElement();
    tmp.visible = false;
    if (currentBrickType == BLUE_BRICK)
    {
        return tmp;
    }
	else if (currentBrickType == PURPLE_BRICK)
    {
        brickSet = &grayBricks;
    }
    else if (currentBrickType == GRAY_BRICK)
    {
        brickSet = &orangeBricks;
    }
    else if (currentBrickType == ORANGE_BRICK)
    {
        brickSet = &yellowBricks;
    }
    else if (currentBrickType == YELLOW_BRICK)
    {
        brickSet = &blueBricks;
    }
    for (auto& brick : *brickSet)
    {
        if (brick.matrixPos == currentBrick.matrixPos)
        {
            return brick;
        }
    }
    return tmp;
}

bool Breakout::BreakBrick(GameUIElement& brick, GameBlockID brickType)
{
    if (brick.isBreaking)
    {
		cameraShake = true;
		shakeTime = 0.5f;

        float shrinkFactor = 0.9f;
        brick.width *= 0.9f;
        brick.height *= 0.9f;

        brick.position.x += (brick.width * (1 - shrinkFactor)) / 2.0f;
        brick.position.y += (brick.height * (1 - shrinkFactor)) / 2.0f;

        int z;
        if (brickType == BLUE_BRICK) {
			z = 0;
        }
		else if (brickType == YELLOW_BRICK) {
            z = 1;
        }
        else if (brickType == ORANGE_BRICK) {
            z = 3;
        }
        else if (brickType == GRAY_BRICK) {
            z = 4;
        }
        else if (brickType == PURPLE_BRICK) {
            z = 5;
		}

        brick.mesh = MeshFactory::CreateRectangle("breaking_brick", glm::vec3(brick.position.x, brick.position.y, z), Colors::ORANGE, brick.width, brick.height);

    }
    return brick.width < 10.0f || brick.height < 5.0f;
}

void Breakout::IncreaseScore(GameBlockID brickType)
{
    if (brickType == PURPLE_BRICK)
    {
        score += 3;
    }
    else if (brickType == YELLOW_BRICK || brickType == ORANGE_BRICK || brickType == GRAY_BRICK)
    {
        score += 6;
    }
    else if (brickType == BLUE_BRICK)
    {
        score += 10;
    }
}

void Breakout::ShakeCamera(float deltaTime)
{
    if (cameraShake)
    {
        shakeTime -= deltaTime;
        if (shakeTime <= 0.0f)
        {
            cameraShake = false;
            camera->SetPosition(glm::vec3(0, 0, 50));
        }
        else
        {
            // calculate progress in order for the shake to diminish over time
            float progress = shakeTime / 0.3f;
            float currentMagnitude = 5.0f * progress;

            // use sin and cos to create a circular shake
            float angle = (float)M_PI * 2.0f * (1.0f - progress);
            float offsetX = currentMagnitude * sin(angle);
            float offsetY = currentMagnitude * cos(angle);

            camera->SetPosition(glm::vec3(offsetX, offsetY, 50));
        }
    }
}

void Breakout::PlayerLostLife()
{
    payerLives--;
	spacePressed = false;
    player = GeneratePlayer(true, glm::vec2(0, 0));
    ball = GenerateBall(true, glm::vec2(0, 0));
    if (payerLives <= 0)
    {
        gameOver = true;
    }
}

void Breakout::CheckUpgrades(UpgradeID id)
{
    if (id == DOUBLE_DAMAGE && score >= 500)
    {
        score -= 500;
        doubleDamage = true;
    }
    else if (id == EXTRA_LIFE && score >= 400)
    {
        score -= 400;
        payerLives++;
    }
    else if (id == EXTRA_BLOCK && score >= 100 && editor->currentMaxBlocks < MAX_BLOCKS)
    {
		score -= 100;
		editor->currentMaxBlocks++;
		editor->GenerateRemainingBlocksMeshes(550.0f, 970.0f, 20.0f, 70.0f, 70.0f);
    }
}

void Breakout::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_SPACE && gameStarted && !spacePressed)
    {
		// launch the ball on a random direction on 45 degree angle
        spacePressed = true;
        int dir = (rand() % 2 == 0) ? 1 : -1;
        ballDirection.x = dir * ballSpeed * sin(glm::radians(45.0f));
        ballDirection.y = ballSpeed * cos(glm::radians(45.0f));
    }
    if (key == GLFW_KEY_R && gameOver) {
        StartGame(false);
    }
    if (key == GLFW_KEY_E && ballDirection.y > 0)
    {
		// prevent entering editor mode while ball is moving down
        gameStarted = false;
		keepPlayerInfo = true;

        editor->GenerateDesignGridMeshes(550.0f, 40.0f, 20.0f, 70.0f, 70.0f);
        editor->GenerateRemainingBlocksMeshes(550.0f, 970.0f, 20.0f, 70.0f, 70.0f);
        editor->GenerateSolidBlock(215.0f, 500.0f, 90.0f, 90.0f);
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
            StartGame(keepPlayerInfo);
        }
        if (!gameStarted)
        {
            UpgradeID type = editor->GetUpgradeButtonUnderMouse(glm::vec2(mouseX, mouseY));
            if (type != NO_UPGRADE)
            {
                CheckUpgrades(type);
            }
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
