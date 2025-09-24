#ifndef PAINTER_H
#define PAINTER_H

#include "Matrix.h"
#include "Vertex.h"
#include <vector>
#include <cstdio>
#include <string>
#include <OpenGL/gl3.h>

// Globals expected by original code
extern float running_time;
extern float fig_scale;

// Camera transform
extern Matrix cameraMatrix;

// Interaction helpers (same signatures as Win code)
inline void changeRotateMatrix(int dx, int dy) {
    cameraMatrix = cameraMatrix * Matrix::RotationY(dx / 50.0f) * Matrix::RotationX(dy / 50.f);
}

inline void changeRotateMatrix2(int dx, int dz) {
    cameraMatrix = cameraMatrix * Matrix::Translation(dx, 0, dz);
}

// Local state
static GLuint cubeVAO = 0, cubeVBO = 0;
static GLuint shaderProgram = 0;
static GLuint shaderProgram2 = 0;
static GLuint shaderProgram3 = 0;
static GLuint shaderProgram4 = 0;
static GLuint shaderProgram5 = 0;
static GLuint shaderProgramAxes = 0;
static GLuint texture = 0;

// Simple image loader (stb)
#define STB_IMAGE_IMPLEMENTATION
#include "/Users/depparain/Downloads/РГЗ/lab_6_glsl/stb_image.h"

static GLuint CreateShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        std::string log(logLength, '\0');
        glGetShaderInfoLog(shader, logLength, nullptr, log.data());
        fprintf(stderr, "Shader compile error:\n%s\n", log.c_str());
    }
    return shader;
}

static bool LoadTexture(const char* filepath) {
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char* data = stbi_load(filepath, &width, &height, &nrChannels, 0);
    if (!data) {
        fprintf(stderr, "Failed to load texture %s\n", filepath);
        return false;
    }
    GLenum format = nrChannels == 1 ? GL_RED : (nrChannels == 3 ? GL_RGB : GL_RGBA);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(data);
    return true;
}

static std::vector<float> generateGraphVertices(float step = 0.03f) {
    std::vector<float> vertices;
    for (float x = -2.0f; x < 2.0f; x += step) {
        for (float z = -2.0f; z < 2.0f; z += step) {
            float y = sinf(10.0f * sqrtf(x * x + z * z)) * 0.1f;
            vertices.push_back(x); vertices.push_back(y); vertices.push_back(z);
        }
    }
    return vertices;
}

static std::vector<float> generateGraph2Vertices(float step = 0.01f, int turns = 5) {
    std::vector<float> vertices;
    float r = 0.2f; float h = 0.05f;
    for (float theta = 0.0f; theta < turns * 2.0f * (float)M_PI; theta += step) {
        float x = r * cosf(theta);
        float z = r * sinf(theta);
        float y = h * theta;
        vertices.push_back(-x); vertices.push_back(-y); vertices.push_back(-z);
    }
    return vertices;
}

static std::vector<float> generateGraph3Vertices(float size = 1.0f) {
    std::vector<float> v;
    float half = size / 2.0f;
    // 6 faces, 4 vertices each, with (x,y,z,u,v)
    auto pushFace = [&](float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3) {
        v.insert(v.end(), {x0,y0,z0,0.0f,0.0f, x1,y1,z1,1.0f,0.0f, x2,y2,z2,1.0f,1.0f, x3,y3,z3,0.0f,1.0f});
    };
    // Front
    pushFace(-half,-half, half,  half,-half, half,  half, half, half, -half, half, half);
    // Back
    pushFace(-half,-half,-half,  half,-half,-half,  half, half,-half, -half, half,-half);
    // Left
    pushFace(-half,-half,-half, -half,-half, half, -half, half, half, -half, half,-half);
    // Right
    pushFace( half,-half,-half,  half,-half, half,  half, half, half,  half, half,-half);
    // Top
    pushFace(-half, half, half,   half, half, half,  half, half,-half, -half, half,-half);
    // Bottom
    pushFace(-half,-half, half,   half,-half, half,  half,-half,-half, -half,-half,-half);
    return v;
}

static std::vector<float> generateGraph4Vertices(float step = 0.02f) {
    std::vector<float> vertices;
    for (float x = -1.0f; x < 1.0f; x += step) {
        for (float z = -1.0f; z < 1.0f; z += step) {
            float y = (x * x + z * z) / 2.0f;
            vertices.push_back(x); vertices.push_back(y); vertices.push_back(z);
        }
    }
    return vertices;
}

static std::vector<float> generateGraph5Vertices(float innerRadius = 0.2f, float outerRadius = 0.4f, float step = 0.1f) {
    std::vector<float> vertices;
    for (float theta = 0.0f; theta < 2.0f * (float)M_PI; theta += step) {
        for (float phi = 0.0f; phi < 2.0f * (float)M_PI; phi += step) {
            float x = (outerRadius + innerRadius * cosf(phi)) * cosf(theta);
            float y = (outerRadius + innerRadius * cosf(phi)) * sinf(theta);
            float z = innerRadius * sinf(phi);
            vertices.push_back(x); vertices.push_back(y); vertices.push_back(z);
        }
    }
    return vertices;
}

static std::vector<float> generateAxesVertices() {
    return {
        -3.0f,  0.0f,  0.0f,   3.0f,  0.0f,  0.0f,
         0.0f, -3.0f,  0.0f,   0.0f,  3.0f,  0.0f,
         0.0f,  0.0f, -3.0f,   0.0f,  0.0f,  3.0f,
         3.0f,  0.0f,  0.0f,   2.8f,  0.1f,  0.0f,
         3.0f,  0.0f,  0.0f,   2.8f, -0.1f,  0.0f,
         0.0f,  3.0f,  0.0f,   0.1f,  2.8f,  0.0f,
         0.0f,  3.0f,  0.0f,  -0.1f,  2.8f,  0.0f,
         0.0f,  0.0f,  3.0f,   0.0f,  0.1f,  2.8f,
         0.0f,  0.0f,  3.0f,   0.0f, -0.1f,  2.8f
    };
}

inline void InitOpenGL() {
    const char* vs = R"(
        #version 330 core
        layout(location = 0) in vec3 position;
        uniform mat4 general_matrix;
        void main(){ gl_Position = general_matrix * vec4(position,1.0); }
    )";
    const char* fs1 = R"(
        #version 330 core
        out vec4 color; void main(){ color = vec4(0.3,0.7,0.9,1.0); }
    )";
    GLuint v = CreateShader(GL_VERTEX_SHADER, vs);
    GLuint f = CreateShader(GL_FRAGMENT_SHADER, fs1);
    shaderProgram = glCreateProgram(); glAttachShader(shaderProgram, v); glAttachShader(shaderProgram, f); glLinkProgram(shaderProgram);
    glDeleteShader(v); glDeleteShader(f);

    const char* fs2 = R"(
        #version 330 core
        out vec4 color; void main(){ color = vec4(0.5,0.4,0.8,1.0); }
    )";
    v = CreateShader(GL_VERTEX_SHADER, vs); f = CreateShader(GL_FRAGMENT_SHADER, fs2);
    shaderProgram2 = glCreateProgram(); glAttachShader(shaderProgram2, v); glAttachShader(shaderProgram2, f); glLinkProgram(shaderProgram2);
    glDeleteShader(v); glDeleteShader(f);

    const char* vs3 = R"(
        #version 330 core
        layout(location = 0) in vec3 position; layout(location = 1) in vec2 texCoord;
        out vec2 TexCoord; uniform mat4 general_matrix;
        void main(){ gl_Position = general_matrix * vec4(position,1.0); TexCoord = texCoord; }
    )";
    const char* fs3 = R"(
        #version 330 core
        in vec2 TexCoord; out vec4 color; uniform sampler2D ourTexture;
        void main(){ color = texture(ourTexture, TexCoord); }
    )";
    v = CreateShader(GL_VERTEX_SHADER, vs3); f = CreateShader(GL_FRAGMENT_SHADER, fs3);
    shaderProgram3 = glCreateProgram(); glAttachShader(shaderProgram3, v); glAttachShader(shaderProgram3, f); glLinkProgram(shaderProgram3);
    glDeleteShader(v); glDeleteShader(f);

    if (!LoadTexture("/Users/depparain/Downloads/РГЗ/lab_6_glsl/texture.jpg")) {
        fprintf(stderr, "Texture load failed\n");
    }
    glUseProgram(shaderProgram3);
    glUniform1i(glGetUniformLocation(shaderProgram3, "ourTexture"), 0);

    std::vector<float> vertices3 = generateGraph3Vertices();
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, vertices3.size() * sizeof(float), vertices3.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (GLvoid*)0); glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (GLvoid*)(3 * sizeof(GLfloat))); glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    const char* fs4 = R"(
        #version 330 core
        out vec4 color; void main(){ color = vec4(0.3,0.8,0.5,1.0); }
    )";
    v = CreateShader(GL_VERTEX_SHADER, vs); f = CreateShader(GL_FRAGMENT_SHADER, fs4);
    shaderProgram4 = glCreateProgram(); glAttachShader(shaderProgram4, v); glAttachShader(shaderProgram4, f); glLinkProgram(shaderProgram4);
    glDeleteShader(v); glDeleteShader(f);

    const char* fs5 = R"(
        #version 330 core
        out vec4 color; void main(){ color = vec4(0.8,0.8,0.1,1.0); }
    )";
    v = CreateShader(GL_VERTEX_SHADER, vs); f = CreateShader(GL_FRAGMENT_SHADER, fs5);
    shaderProgram5 = glCreateProgram(); glAttachShader(shaderProgram5, v); glAttachShader(shaderProgram5, f); glLinkProgram(shaderProgram5);
    glDeleteShader(v); glDeleteShader(f);

    const char* fsAxes = R"(
        #version 330 core
        out vec4 color; uniform vec4 axis_color; void main(){ color = axis_color; }
    )";
    v = CreateShader(GL_VERTEX_SHADER, vs); f = CreateShader(GL_FRAGMENT_SHADER, fsAxes);
    shaderProgramAxes = glCreateProgram(); glAttachShader(shaderProgramAxes, v); glAttachShader(shaderProgramAxes, f); glLinkProgram(shaderProgramAxes);
    glDeleteShader(v); glDeleteShader(f);

    glEnable(GL_DEPTH_TEST);
}

inline void Draw(int width, int height) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Matrix general_matrix = Matrix::Scale(fig_scale, fig_scale, fig_scale) * cameraMatrix * Matrix::Perspective(45.0f, (float)width / (float)height, 0.05f, 60.0f);

    glUseProgram(shaderProgram);
    std::vector<float> vertices = generateGraphVertices();
    GLuint matrixLocation = glGetUniformLocation(shaderProgram, "general_matrix");
    glUniformMatrix4fv(matrixLocation, 1, GL_FALSE, &general_matrix.M[0][0]);
    GLuint VBO, VAO; glGenBuffers(1, &VBO); glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glGenVertexArrays(1, &VAO); glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0); glEnableVertexAttribArray(0);
    glDrawArrays(GL_POINTS, 0, vertices.size() / 3);
    glBindVertexArray(0); glDeleteVertexArrays(1, &VAO); glDeleteBuffers(1, &VBO);

    Matrix general_matrix_2 = Matrix::Translation(-2, 2, -2) * Matrix::Scale(fig_scale, fig_scale, fig_scale) * cameraMatrix * Matrix::Perspective(45.0f, (float)width / (float)height, 0.05f, 60.0f);
    glUseProgram(shaderProgram2);
    std::vector<float> vertices2 = generateGraph2Vertices();
    matrixLocation = glGetUniformLocation(shaderProgram2, "general_matrix");
    glUniformMatrix4fv(matrixLocation, 1, GL_FALSE, &general_matrix_2.M[0][0]);
    glGenBuffers(1, &VBO); glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices2.size() * sizeof(float), vertices2.data(), GL_STATIC_DRAW);
    glGenVertexArrays(1, &VAO); glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0); glEnableVertexAttribArray(0);
    glDrawArrays(GL_POINTS, 0, vertices2.size() / 3);
    glBindVertexArray(0); glDeleteVertexArrays(1, &VAO); glDeleteBuffers(1, &VBO);

    Matrix general_matrix_cube = Matrix::Translation(1, 1, 1) * Matrix::Scale(fig_scale, fig_scale, fig_scale) * cameraMatrix * Matrix::Perspective(45.0f, (float)width / (float)height, 0.05f, 60.0f);
    glUseProgram(shaderProgram3);
    matrixLocation = glGetUniformLocation(shaderProgram3, "general_matrix");
    glUniformMatrix4fv(matrixLocation, 1, GL_FALSE, &general_matrix_cube.M[0][0]);
    glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, texture);
    glBindVertexArray(cubeVAO);
    for (int i = 0; i < 6; ++i) { glDrawArrays(GL_TRIANGLE_FAN, i * 4, 4); }
    glBindVertexArray(0);

    Matrix general_matrix_4 = Matrix::Translation(-2, -2, -2) * Matrix::Scale(fig_scale, fig_scale, fig_scale) * cameraMatrix * Matrix::Perspective(45.0f, (float)width / (float)height, 0.05f, 60.0f);
    glUseProgram(shaderProgram4);
    std::vector<float> vertices4 = generateGraph4Vertices();
    matrixLocation = glGetUniformLocation(shaderProgram4, "general_matrix");
    glUniformMatrix4fv(matrixLocation, 1, GL_FALSE, &general_matrix_4.M[0][0]);
    glGenBuffers(1, &VBO); glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices4.size() * sizeof(float), vertices4.data(), GL_STATIC_DRAW);
    glGenVertexArrays(1, &VAO); glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0); glEnableVertexAttribArray(0);
    glDrawArrays(GL_POINTS, 0, vertices4.size() / 3);
    glBindVertexArray(0); glDeleteVertexArrays(1, &VAO); glDeleteBuffers(1, &VBO);

    Matrix general_matrix_5 = Matrix::Translation(1, -1, 1) * Matrix::Scale(fig_scale, fig_scale, fig_scale) * cameraMatrix * Matrix::Perspective(45.0f, (float)width / (float)height, 0.05f, 60.0f);
    glUseProgram(shaderProgram5);
    std::vector<float> vertices5 = generateGraph5Vertices();
    matrixLocation = glGetUniformLocation(shaderProgram5, "general_matrix");
    glUniformMatrix4fv(matrixLocation, 1, GL_FALSE, &general_matrix_5.M[0][0]);
    glGenBuffers(1, &VBO); glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices5.size() * sizeof(float), vertices5.data(), GL_STATIC_DRAW);
    glGenVertexArrays(1, &VAO); glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0); glEnableVertexAttribArray(0);
    glDrawArrays(GL_POINTS, 0, vertices5.size() / 3);
    glBindVertexArray(0); glDeleteVertexArrays(1, &VAO); glDeleteBuffers(1, &VBO);

    glUseProgram(shaderProgramAxes);
    GLuint colorLocation = glGetUniformLocation(shaderProgramAxes, "axis_color");
    matrixLocation = glGetUniformLocation(shaderProgramAxes, "general_matrix");
    glUniformMatrix4fv(matrixLocation, 1, GL_FALSE, &general_matrix.M[0][0]);
    std::vector<float> axes = generateAxesVertices();
    glGenBuffers(1, &VBO); glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, axes.size() * sizeof(float), axes.data(), GL_STATIC_DRAW);
    glGenVertexArrays(1, &VAO); glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0); glEnableVertexAttribArray(0);
    glUniform4f(colorLocation, 1.0f, 0.0f, 0.0f, 1.0f); glDrawArrays(GL_LINES, 0, 2); glDrawArrays(GL_LINES, 6, 2); glDrawArrays(GL_LINES, 8, 2);
    glUniform4f(colorLocation, 0.0f, 1.0f, 0.0f, 1.0f); glDrawArrays(GL_LINES, 2, 2); glDrawArrays(GL_LINES, 10, 2); glDrawArrays(GL_LINES, 12, 2);
    glUniform4f(colorLocation, 0.0f, 0.0f, 1.0f, 1.0f); glDrawArrays(GL_LINES, 4, 2); glDrawArrays(GL_LINES, 14, 2); glDrawArrays(GL_LINES, 16, 2);
    glBindVertexArray(0); glDeleteVertexArrays(1, &VAO); glDeleteBuffers(1, &VBO);
}

#endif // PAINTER_H


