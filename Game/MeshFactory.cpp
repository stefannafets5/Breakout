#include "lab_m1/Breakout/Game/MeshFactory.h"

namespace MeshFactory
{
    Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, glm::vec3 color, float length, bool fill)
    {
        glm::vec3 corner = leftBottomCorner;

        std::vector<VertexFormat> vertices =
        {
            VertexFormat(corner, color),
            VertexFormat(corner + glm::vec3(length, 0, 0), color),
            VertexFormat(corner + glm::vec3(length, length, 0), color),
            VertexFormat(corner + glm::vec3(0, length, 0), color)
        };

        Mesh* square = new Mesh(name);
        std::vector<unsigned int> indices = { 0, 1, 2, 3 };

        if (!fill) {
            square->SetDrawMode(GL_LINE_LOOP);
        }
        else {
            indices = { 0, 1, 2,
                        0, 2, 3 };
        }

        square->InitFromData(vertices, indices);
        return square;
    }

    Mesh* CreateTriangle(const std::string& name, glm::vec3 leftBottomCorner, glm::vec3 color, float length, bool fill)
    {
        glm::vec3 corner = leftBottomCorner;

        std::vector<VertexFormat> vertices =
        {
            VertexFormat(corner, color),
            VertexFormat(corner + glm::vec3(length, 0, 0), color),
            VertexFormat(corner + glm::vec3(length / 2, length, 0), color)
        };

        Mesh* triangle = new Mesh(name);
        std::vector<unsigned int> indices = { 0, 1, 2 };

        if (!fill) {
            triangle->SetDrawMode(GL_LINE_LOOP);
        }

        triangle->InitFromData(vertices, indices);
        return triangle;
    }
}