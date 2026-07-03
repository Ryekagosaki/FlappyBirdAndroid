#include "Renderer.h"

#include <android/log.h>
#include <cmath>

namespace {
constexpr int kMaxSprites = 768;

const char* kVertexShader = R"(
    precision mediump float;
    attribute vec2 aPosition;
    attribute vec4 aColor;
    uniform vec2 uResolution;
    varying vec4 vColor;
    void main() {
        vec2 zeroToOne = aPosition / uResolution;
        vec2 clip = zeroToOne * 2.0 - 1.0;
        gl_Position = vec4(clip.x, -clip.y, 0.0, 1.0);
        vColor = aColor;
    }
)";

const char* kFragmentShader = R"(
    precision mediump float;
    varying vec4 vColor;
    void main() {
        gl_FragColor = vColor;
    }
)";
}

Renderer::~Renderer() {
    shutdown();
}

void Renderer::init() {
    createPipeline();
    vertices_.reserve(kMaxSprites * 6);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::resize(int width, int height) {
    screenWidth_ = width > 0 ? width : 1;
    screenHeight_ = height > 0 ? height : 1;
    glViewport(0, 0, screenWidth_, screenHeight_);

    worldHeight_ = 16.0f;
    worldWidth_ = worldHeight_ * static_cast<float>(screenWidth_) / static_cast<float>(screenHeight_);
}

void Renderer::beginFrame() {
    glClearColor(0.42f, 0.77f, 0.92f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    vertices_.clear();
}

void Renderer::drawSprite(const Sprite& sprite) {
    const float sx = static_cast<float>(screenWidth_) / worldWidth_;
    const float sy = static_cast<float>(screenHeight_) / worldHeight_;

    const float x = sprite.rect.x * sx;
    const float y = sprite.rect.y * sy;
    const float w = sprite.rect.w * sx;
    const float h = sprite.rect.h * sy;
    const Color c = sprite.color;

    const Vertex v0{x, y, c.r, c.g, c.b, c.a};
    const Vertex v1{x + w, y, c.r, c.g, c.b, c.a};
    const Vertex v2{x, y + h, c.r, c.g, c.b, c.a};
    const Vertex v3{x + w, y + h, c.r, c.g, c.b, c.a};

    vertices_.push_back(v0);
    vertices_.push_back(v2);
    vertices_.push_back(v1);
    vertices_.push_back(v1);
    vertices_.push_back(v2);
    vertices_.push_back(v3);
}

void Renderer::drawEllipse(const Rect& rect, const Color& color, int segments) {
    const float sx = static_cast<float>(screenWidth_) / worldWidth_;
    const float sy = static_cast<float>(screenHeight_) / worldHeight_;
    const float cx = (rect.x + rect.w * 0.5f) * sx;
    const float cy = (rect.y + rect.h * 0.5f) * sy;
    const float rx = rect.w * 0.5f * sx;
    const float ry = rect.h * 0.5f * sy;
    const Vertex center{cx, cy, color.r, color.g, color.b, color.a};
    const float step = 6.28318530718f / static_cast<float>(segments);

    for (int i = 0; i < segments; ++i) {
        const float a0 = step * static_cast<float>(i);
        const float a1 = step * static_cast<float>(i + 1);
        vertices_.push_back(center);
        vertices_.push_back({cx + std::cos(a0) * rx, cy + std::sin(a0) * ry, color.r, color.g, color.b, color.a});
        vertices_.push_back({cx + std::cos(a1) * rx, cy + std::sin(a1) * ry, color.r, color.g, color.b, color.a});
    }
}

void Renderer::endFrame() {
    if (vertices_.empty()) {
        return;
    }

    glUseProgram(program_);
    glUniform2f(uResolution_, static_cast<float>(screenWidth_), static_cast<float>(screenHeight_));
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(vertices_.size() * sizeof(Vertex)),
                 vertices_.data(),
                 GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(static_cast<GLuint>(aPosition_));
    glVertexAttribPointer(static_cast<GLuint>(aPosition_),
                          2,
                          GL_FLOAT,
                          GL_FALSE,
                          sizeof(Vertex),
                          reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(static_cast<GLuint>(aColor_));
    glVertexAttribPointer(static_cast<GLuint>(aColor_),
                          4,
                          GL_FLOAT,
                          GL_FALSE,
                          sizeof(Vertex),
                          reinterpret_cast<void*>(sizeof(float) * 2));
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertices_.size()));
    glDisableVertexAttribArray(static_cast<GLuint>(aPosition_));
    glDisableVertexAttribArray(static_cast<GLuint>(aColor_));
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Renderer::shutdown() {
    if (vbo_ != 0) {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }
    if (program_ != 0) {
        glDeleteProgram(program_);
        program_ = 0;
    }
}

GLuint Renderer::compileShader(GLenum type, const char* source) {
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512] = {};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        __android_log_print(ANDROID_LOG_ERROR, "FlappyCpp", "Shader compile failed: %s", log);
    }
    return shader;
}

void Renderer::createPipeline() {
    shutdown();

    const GLuint vertex = compileShader(GL_VERTEX_SHADER, kVertexShader);
    const GLuint fragment = compileShader(GL_FRAGMENT_SHADER, kFragmentShader);
    program_ = glCreateProgram();
    glAttachShader(program_, vertex);
    glAttachShader(program_, fragment);
    glLinkProgram(program_);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint ok = 0;
    glGetProgramiv(program_, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[512] = {};
        glGetProgramInfoLog(program_, sizeof(log), nullptr, log);
        __android_log_print(ANDROID_LOG_ERROR, "FlappyCpp", "Program link failed: %s", log);
    }

    uResolution_ = glGetUniformLocation(program_, "uResolution");
    aPosition_ = glGetAttribLocation(program_, "aPosition");
    aColor_ = glGetAttribLocation(program_, "aColor");
    glGenBuffers(1, &vbo_);
}
