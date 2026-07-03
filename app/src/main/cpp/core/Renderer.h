#pragma once

#include <GLES3/gl3.h>
#include <vector>
#include "MathTypes.h"

struct Sprite {
    Rect rect;
    Color color;
};

class Renderer {
public:
    ~Renderer();

    void init();
    void resize(int width, int height);
    void beginFrame();
    void drawSprite(const Sprite& sprite);
    void drawEllipse(const Rect& rect, const Color& color, int segments = 28);
    void endFrame();
    void shutdown();

    float worldWidth() const { return worldWidth_; }
    float worldHeight() const { return worldHeight_; }

private:
    struct Vertex {
        float x, y;
        float r, g, b, a;
    };

    GLuint program_ = 0;
    GLuint vbo_ = 0;
    GLint uResolution_ = -1;
    GLint aPosition_ = -1;
    GLint aColor_ = -1;
    int screenWidth_ = 1;
    int screenHeight_ = 1;
    float worldWidth_ = 9.0f;
    float worldHeight_ = 16.0f;
    std::vector<Vertex> vertices_;

    GLuint compileShader(GLenum type, const char* source);
    void createPipeline();
};
