#include "mesh3D.h"

Mesh* mesh3D::CreateSquare(const string& name, glm::vec3 color)
{
	std::vector<VertexFormat> vertices =
    {
        VertexFormat(glm::vec3(0, 0, 0), color), 
        VertexFormat(glm::vec3(1, 0, 0), color), 
        VertexFormat(glm::vec3(1, 0, 1), color), 
        VertexFormat(glm::vec3(0, 0, 1), color)
    };

    std::vector<unsigned int> indices = { 0, 1, 2, 3, 0, 2 }; 
    
	Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* mesh3D::CreateCylinder(const std::string& name, glm::vec3 color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    int resolution = 32;
    float radius = 0.5f;
    float height = 1.0f;
    
    vertices.push_back(VertexFormat(glm::vec3(0, 0, 0), color));      
    vertices.push_back(VertexFormat(glm::vec3(0, height, 0), color));

    for (int i = 0; i < resolution; i++) {
        float angle = 2.0f * 3.14159f * i / resolution;
        float x = radius * cos(angle);
        float z = radius * sin(angle);

        vertices.push_back(VertexFormat(glm::vec3(x, 0, z), color));      
        vertices.push_back(VertexFormat(glm::vec3(x, height, z), color));
    }

    for (int i = 0; i < resolution; i++) {
        int next = (i + 1) % resolution;
        int bottom1 = 2 + i * 2;
        int top1    = 2 + i * 2 + 1;
        int bottom2 = 2 + next * 2;
        int top2    = 2 + next * 2 + 1;

        indices.push_back(bottom1); indices.push_back(top1); indices.push_back(bottom2);
        indices.push_back(bottom2); indices.push_back(top1); indices.push_back(top2);

        indices.push_back(0); indices.push_back(bottom2); indices.push_back(bottom1); // Jos
        indices.push_back(1); indices.push_back(top1);    indices.push_back(top2);    // Sus
    }

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* mesh3D::CreateCube(const std::string& name, glm::vec3 color)
{
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(glm::vec3(-0.5f, -0.5f,  0.5f), color),
        VertexFormat(glm::vec3( 0.5f, -0.5f,  0.5f), color),
        VertexFormat(glm::vec3(-0.5f,  0.5f,  0.5f), color),
        VertexFormat(glm::vec3( 0.5f,  0.5f,  0.5f), color),
        VertexFormat(glm::vec3(-0.5f, -0.5f, -0.5f), color),
        VertexFormat(glm::vec3( 0.5f, -0.5f, -0.5f), color),
        VertexFormat(glm::vec3(-0.5f,  0.5f, -0.5f), color),
        VertexFormat(glm::vec3( 0.5f,  0.5f, -0.5f), color)
    };

    std::vector<unsigned int> indices =
    {
        0, 1, 2,    1, 3, 2,
        2, 3, 7,    2, 7, 6,
        1, 7, 3,    1, 5, 7,
        6, 7, 4,    7, 5, 4,
        0, 4, 1,    1, 4, 5,
        2, 6, 4,    0, 2, 4,
    };

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* mesh3D::CreatePyramid(const std::string& name, glm::vec3 color)
{
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(glm::vec3(0, 0.5f, 0), color), 

        VertexFormat(glm::vec3(-0.5f, -0.5f,  0.5f), color), 
        VertexFormat(glm::vec3( 0.5f, -0.5f,  0.5f), color), 
        VertexFormat(glm::vec3( 0.5f, -0.5f, -0.5f), color), 
        VertexFormat(glm::vec3(-0.5f, -0.5f, -0.5f), color)  
    };

    std::vector<unsigned int> indices =
    {
        1, 2, 0, 
        2, 3, 0, 
        3, 4, 0, 
        4, 1, 0,

        1, 3, 2, 
        1, 4, 3
    };

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* mesh3D::CreateParallelogram(const std::string& name, glm::vec3 color)
{
    
    float width = 1.0f;   
    float length = 1.0f;  
    float shear = 0.3f;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(glm::vec3(0, 0, 0), color), 
        
        VertexFormat(glm::vec3(width, 0, 0), color), 
        
        VertexFormat(glm::vec3(width + shear, 0, length), color), 
      
        VertexFormat(glm::vec3(shear, 0, length), color)
    };
    std::vector<unsigned int> indices = { 0, 1, 2, 0, 2, 3 };

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}