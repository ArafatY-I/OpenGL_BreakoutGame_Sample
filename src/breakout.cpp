#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cmath>

// Screen dimensions
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;

// Game Structures
struct Paddle {
    float x = 0.0f;
    float width = 0.3f;
    float height = 0.04f;
    float y = -0.85f;
    float speed = 1.5f;
};

struct Ball {
    float x = 0.0f;
    float y = -0.7f;
    float radius = 0.025f;
    float vx = 0.8f;
    float vy = 1.2f;
};

struct Brick {
    float x, y;
    float width, height;
    bool active;
    float r, g, b;
};

// Global Game State
Paddle paddle;
Ball ball;
std::vector<Brick> bricks;
int score = 0;
bool moveLeft = false;
bool moveRight = false;

// Shader handles
unsigned int shaderProgram;
unsigned int quadVAO, quadVBO;
int colorLoc, offsetLoc, scaleLoc;

// Shaders for Modern Core Profile
const char* vertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec2 aPos;
    uniform vec2 uOffset;
    uniform vec2 uScale;
    void main() {
        gl_Position = vec4(aPos * uScale + uOffset, 0.0, 1.0);
    }
)";

const char* fragmentShaderSource = R"(
    #version 330 core
    out vec4 FragColor;
    uniform vec3 uColor;
    void main() {
        FragColor = vec4(uColor, 1.0);
    }
)";

void initRenderData() {
    // Quad unit box centered at origin (-0.5 to 0.5)
    float vertices[] = {
        -0.5f, -0.5f,
         0.5f, -0.5f,
         0.5f,  0.5f,
        -0.5f, -0.5f,
         0.5f,  0.5f,
        -0.5f,  0.5f
    };

    // Shaders Compilation
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    colorLoc = glGetUniformLocation(shaderProgram, "uColor");
    offsetLoc = glGetUniformLocation(shaderProgram, "uOffset");
    scaleLoc = glGetUniformLocation(shaderProgram, "uScale");

    // Buffers Setup
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);

    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

void initBricks() {
    bricks.clear();
    int rows = 5;
    int cols = 8;
    float brickWidth = 0.2f;
    float brickHeight = 0.06f;
    float startX = -0.9f;
    float startY = 0.8f;
    float padding = 0.03f;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            Brick brick;
            brick.x = startX + j * (brickWidth + padding) + brickWidth / 2.0f;
            brick.y = startY - i * (brickHeight + padding);
            brick.width = brickWidth;
            brick.height = brickHeight;
            brick.active = true;

            brick.r = 1.0f - (i * 0.15f);
            brick.g = 0.2f + (i * 0.15f);
            brick.b = 0.4f + (i * 0.1f);

            bricks.push_back(brick);
        }
    }
}

void drawShape(float x, float y, float w, float h, float r, float g, float b) {
    glUniform2f(offsetLoc, x, y);
    glUniform2f(scaleLoc, w, h);
    glUniform3f(colorLoc, r, g, b);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_LEFT || key == GLFW_KEY_A) moveLeft = true;
        if (key == GLFW_KEY_RIGHT || key == GLFW_KEY_D) moveRight = true;
        if (key == GLFW_KEY_R) {
            paddle.x = 0.0f;
            ball.x = 0.0f;
            ball.y = -0.7f;
            ball.vx = 0.8f;
            ball.vy = 1.2f;
            score = 0;
            initBricks();
        }
    }
    if (action == GLFW_RELEASE) {
        if (key == GLFW_KEY_LEFT || key == GLFW_KEY_A) moveLeft = false;
        if (key == GLFW_KEY_RIGHT || key == GLFW_KEY_D) moveRight = false;
    }
}

void updateGame(float deltaTime) {
    if (moveLeft) paddle.x -= paddle.speed * deltaTime;
    if (moveRight) paddle.x += paddle.speed * deltaTime;

    float halfPaddle = paddle.width / 2.0f;
    if (paddle.x - halfPaddle < -1.0f) paddle.x = -1.0f + halfPaddle;
    if (paddle.x + halfPaddle > 1.0f) paddle.x = 1.0f - halfPaddle;

    ball.x += ball.vx * deltaTime;
    ball.y += ball.vy * deltaTime;

    if (ball.x - ball.radius <= -1.0f || ball.x + ball.radius >= 1.0f) ball.vx = -ball.vx;
    if (ball.y + ball.radius >= 1.0f) ball.vy = -ball.vy;

    if (ball.y - ball.radius <= -1.0f) {
        std::cout << "GAME OVER! Final Score: " << score << " | Press 'R' to Restart\n";
        ball.x = 0.0f;
        ball.y = -0.7f;
        ball.vx = 0.0f;
        ball.vy = 0.0f;
    }

    if (ball.y - ball.radius <= paddle.y + paddle.height / 2.0f &&
        ball.y + ball.radius >= paddle.y - paddle.height / 2.0f &&
        ball.x >= paddle.x - halfPaddle &&
        ball.x <= paddle.x + halfPaddle) {

        if (ball.vy < 0) {
            ball.vy = -ball.vy;
            float hitOffset = (ball.x - paddle.x) / halfPaddle;
            ball.vx = hitOffset * 1.2f;
        }
    }

    for (auto& brick : bricks) {
        if (!brick.active) continue;

        float bLeft = brick.x - brick.width / 2.0f;
        float bRight = brick.x + brick.width / 2.0f;
        float bBottom = brick.y - brick.height / 2.0f;
        float bTop = brick.y + brick.height / 2.0f;

        if (ball.x + ball.radius >= bLeft && ball.x - ball.radius <= bRight &&
            ball.y + ball.radius >= bBottom && ball.y - ball.radius <= bTop) {
            
            brick.active = false;
            ball.vy = -ball.vy;
            score += 10;
            std::cout << "Score: " << score << "\n";
            break;
        }
    }
}

int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "OpenGL Core Breakout Game", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, keyCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    initRenderData();
    initBricks();

    float lastFrameTime = static_cast<float>(glfwGetTime());

    std::cout << "===========================================\n";
    std::cout << " CONTROLS:\n";
    std::cout << " A / Left Arrow  : Move Left\n";
    std::cout << " D / Right Arrow : Move Right\n";
    std::cout << " R               : Restart Game\n";
    std::cout << "===========================================\n";

    while (!glfwWindowShouldClose(window)) {
        float currentFrameTime = static_cast<float>(glfwGetTime());
        float deltaTime = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;

        updateGame(deltaTime);

        glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(quadVAO);

        // Bricks
        for (const auto& brick : bricks) {
            if (brick.active) {
                drawShape(brick.x, brick.y, brick.width, brick.height, brick.r, brick.g, brick.b);
            }
        }

        // Paddle
        drawShape(paddle.x, paddle.y, paddle.width, paddle.height, 0.2f, 0.8f, 1.0f);

        // Ball
        drawShape(ball.x, ball.y, ball.radius * 2.0f, ball.radius * 2.0f, 1.0f, 0.9f, 0.2f);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &quadVBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}