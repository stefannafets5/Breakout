#include "lab_m1/Breakout/Game/MeshFactory.h"

namespace MeshFactory
{
    Mesh* CreateRectangle(const std::string& name, glm::vec3 leftBottomCorner, glm::vec3 color, float width, float height)
    {
        glm::vec3 corner = leftBottomCorner;

        std::vector<VertexFormat> vertices =
        {
            VertexFormat(corner, color),
            VertexFormat(corner + glm::vec3(width, 0, 0), color),
            VertexFormat(corner + glm::vec3(width, height, 0), color),
            VertexFormat(corner + glm::vec3(0, height, 0), color)
        };

        Mesh* square = new Mesh(name);
        std::vector<unsigned int> indices = { 0, 1, 2,
                                              0, 2, 3 };

        square->InitFromData(vertices, indices);
        return square;
    }

    Mesh* MeshFactory::CreateStartButton(const std::string& name, glm::vec3 leftBottomCorner, glm::vec3 color, float width, float height)
    {
        glm::vec3 botl = leftBottomCorner;
        glm::vec3 botr = leftBottomCorner + glm::vec3(width, 0, 0);
        glm::vec3 topr = leftBottomCorner + glm::vec3(width, height, 0);
        glm::vec3 topl = leftBottomCorner + glm::vec3(0, height, 0);
        glm::vec3 mid = leftBottomCorner + glm::vec3(width / 2.0f, height / 2.0f, 0);

        std::vector<VertexFormat> vertices =
        {
            VertexFormat(botl, color),
            VertexFormat(botr, color),
            VertexFormat(mid, color),
            VertexFormat(topr, color),
            VertexFormat(topl, color)
        };

        Mesh* startButton = new Mesh(name);
        
        std::vector<unsigned int> indices = { 0, 1, 2,
                                              0, 2, 4,
                                              4, 2, 3 };

        startButton->InitFromData(vertices, indices);

        return startButton;
    }
}