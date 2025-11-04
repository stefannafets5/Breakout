#include "lab_m1/Breakout/Game/Breakout.h"
#include "lab_m1/Breakout/Game/MeshFactory.h"
#include "lab_m1/Breakout/Game/Colors.h"

#include <vector>
#include <string>
#include <iostream>
#include <algorithm>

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

    //DE TEST
    //StartGame();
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
        RenderGameScene(PURPLE_BRICK);
		RenderGameScene(GRAY_BRICK);
        RenderGameScene(ORANGE_BRICK);
		RenderGameScene(YELLOW_BRICK);
		RenderGameScene(BLUE_BRICK);

		// move player and restrict within screen bounds
        if (window->KeyHold(GLFW_KEY_LEFT))
        {
            player = GeneratePlayer(false, glm::vec2(max(0.0f - leftPlayerColumn * playerShipBlockWidth, bottomLeft.x - playerSpeed), 50));
        }
        else if (window->KeyHold(GLFW_KEY_RIGHT)) 
        {
            player = GeneratePlayer(false, glm::vec2(min(1920.0f - (playerShipWidth + leftPlayerColumn) * playerShipBlockWidth, bottomLeft.x + playerSpeed), 50));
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
    payerLives = 3;
    score = 0;
    // DE PUS INAPOI 12 DIN FIECARE
	player = GeneratePlayer(true, glm::vec2(0, 0));
    purpleBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 8, 6, Colors::PURPLE);
    grayBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 9, 6, Colors::GRAY);
	orangeBricks = GenerateBricksGrid(0.0f, 500.0f,2.0f, 158.1f, 80.0f, 10, 6, Colors::ORANGE);
	yellowBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 11, 6, Colors::YELLOW);
	blueBricks = GenerateBricksGrid(0.0f, 500.0f, 2.0f, 158.1f, 80.0f, 12, 6, Colors::BLUE);
}

GameUIElement Breakout::GeneratePlayer(bool center, glm::vec2 botLeft)
{
    if (botLeft == glm::vec2(0, 0))
    {
        botLeft = glm::vec2(810, 50);
    }
    int rows = (int)editor->designedShip.size();
    int cols = (int)editor->designedShip[0].size();
    float blockWidth = 20.0f;
    float blockHeight = 20.0f;
    float spacing = 0.0f;

    if (center)
    {
        // Find the width of the designed ship in cells in order to center it
        int minCol = cols, maxCol = -1, minrow = rows, maxrow = -1;
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (editor->designedShip[i][j])
                {
                    if (j < minCol) minCol = j;
                    if (j > maxCol) maxCol = j;
					if (i < minrow) minrow = i;
					if (i > maxrow) maxrow = i;
                }
            }
        }
		leftPlayerColumn = minCol;
        playerShipWidth = (maxCol - minCol) + 1;
		int playerShipHeight = (maxrow - minrow) + 1;
        // Center the ship horizontally
        float center = minCol + (playerShipWidth / 2.0f);
        botLeft = glm::vec2(960 - center * blockWidth, 50);

        // de bagat si offsetul care e fata de stanga matricei si de lungimea navei
		playerBox = AABB();
        playerBox.min = bottomLeft;
        playerBox.max = bottomLeft + glm::vec2(
            playerShipWidth * blockWidth + (playerShipWidth - 1) * spacing,
            playerShipHeight * blockHeight + (playerShipHeight - 1) * spacing
        );
    }
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    unsigned int indexOffset = 0;

	// Generate vertices and indices for the ship at center location
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (editor->designedShip[i][j])
            {
                glm::vec3 blockPos(botLeft.x + j * (blockWidth + spacing), botLeft.y + i * (blockHeight + spacing), 0);

                vertices.push_back(VertexFormat(blockPos, Colors::GRAY));
                vertices.push_back(VertexFormat(blockPos + glm::vec3(blockWidth, 0, 0), Colors::GRAY));
                vertices.push_back(VertexFormat(blockPos + glm::vec3(blockWidth, blockHeight, 0), Colors::GRAY));
                vertices.push_back(VertexFormat(blockPos + glm::vec3(0, blockHeight, 0), Colors::GRAY));

                indices.push_back(indexOffset);
                indices.push_back(indexOffset + 1);
                indices.push_back(indexOffset + 2);

                indices.push_back(indexOffset);
                indices.push_back(indexOffset + 2);
                indices.push_back(indexOffset + 3);

                indexOffset += 4;
            }
        }
    }

    Mesh* playerMesh = new Mesh("player_ship");
    playerMesh->InitFromData(vertices, indices);
    player = GenerateGameUIElement(botLeft, cols * blockWidth, rows * blockHeight, GameBlockID::PLAYER, playerMesh, true, glm::ivec2(0, 0));
	bottomLeft = botLeft;
    return player;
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
