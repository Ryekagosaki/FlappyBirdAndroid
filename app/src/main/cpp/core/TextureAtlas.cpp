#include "TextureAtlas.h"
#include <android/log.h>
#include <cmath>

void TextureAtlas::loadFromFile(const std::string& filename) {
    // Placeholder - would load PNG using stb_image
    __android_log_print(ANDROID_LOG_INFO, "FlappyCpp", "Loading texture: %s", filename.c_str());
}

void TextureAtlas::loadFromData(const unsigned char* data, int width, int height, int channels) {
    (void)channels;
    AtlasInfo info;
    info.textureId = loadTexture(width, height, data);
    info.width = width;
    info.height = height;
    atlases_.push_back(info);
}

void TextureAtlas::bind(int atlasId) const {
    if (atlasId >= 0 && atlasId < static_cast<int>(atlases_.size())) {
        glBindTexture(GL_TEXTURE_2D, atlases_[atlasId].textureId);
    }
}

void TextureAtlas::unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}

const TextureAtlas::Frame* TextureAtlas::getFrame(const std::string& name, int atlasId) const {
    if (atlasId < 0 || atlasId >= static_cast<int>(atlases_.size())) return nullptr;
    auto it = atlases_[atlasId].frames.find(name);
    if (it != atlases_[atlasId].frames.end()) {
        return &it->second;
    }
    return nullptr;
}

GLint uTextureAtlas_ = -1;
void SpriteBatch::createShaders() {
    const char* vertexShader = R"(
        precision mediump float;
        attribute vec2 aPosition;
        attribute vec2 aTexCoord;
        attribute vec4 aColor;
        uniform vec2 uResolution;
        uniform sampler2D uTexture;
        varying vec2 vTexCoord;
        varying vec4 vColor;
        void main() {
            vec2 zeroToOne = aPosition / uResolution;
            vec2 clip = zeroToOne * 2.0 - 1.0;
            gl_Position = vec4(clip.x, -clip.y, 0.0, 1.0);
            vTexCoord = aTexCoord;
            vColor = aColor;
        }
    )";

    const char* fragmentShader = R"(
        precision mediump float;
        varying vec2 vTexCoord;
        varying vec4 vColor;
        uniform sampler2D uTexture;
        void main() {
            vec4 texColor = texture2D(uTexture, vTexCoord);
            gl_FragColor = texColor * vColor;
        }
    )";

    // Compile shaders (similar to Renderer.cpp)
    auto compile = [](GLenum type, const char* src) -> GLuint {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);
        return shader;
    };

    GLuint vs = compile(GL_VERTEX_SHADER, vertexShader);
    GLuint fs = compile(GL_FRAGMENT_SHADER, fragmentShader);
    
    program_ = glCreateProgram();
    glAttachShader(program_, vs);
    glAttachShader(program_, fs);
    glLinkProgram(program_);
    glDeleteShader(vs);
    glDeleteShader(fs);

    uResolution_ = glGetUniformLocation(program_, "uResolution");
    uTexture_ = glGetUniformLocation(program_, "uTexture");
    glGenBuffers(1, &vbo_);
    glGenVertexArrays(1, &vao_);
}

void SpriteBatch::init() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    createShaders();
}

void SpriteBatch::begin() {
    vertices_.clear();
}

void SpriteBatch::resize(int width, int height) {
    screenWidth_ = width > 0 ? width : 1;
    screenHeight_ = height > 0 ? height : 1;
}

void SpriteBatch::drawSprite(float x, float y, float w, float h, const TextureAtlas::Frame* frame, const Color& tint) {
    if (!frame) return;
    
    const float sx = static_cast<float>(screenWidth_);
    const float sy = static_cast<float>(screenHeight_);
    
    float vx = x * sx;
    float vy = y * sy;
    float vw = w * sx;
    float vh = h * sy;
    
    const float u1 = frame->u1, v1 = frame->v1;
    const float u2 = frame->u2, v2 = frame->v2;
    
    // Bottom-left
    vertices_.push_back({vx, vy, u1, v2, tint.r, tint.g, tint.b, tint.a});
    // Top-left
    vertices_.push_back({vx, vy + vh, u1, v1, tint.r, tint.g, tint.b, tint.a});
    // Bottom-right
    vertices_.push_back({vx + vw, vy, u2, v2, tint.r, tint.g, tint.b, tint.a});
    // Top-right
    vertices_.push_back({vx + vw, vy + vh, u2, v1, tint.r, tint.g, tint.b, tint.a});
}

void SpriteBatch::drawSpriteRotated(float x, float y, float w, float h, float rotation, const TextureAtlas::Frame* frame, const Color& tint) {
    if (!frame) return;
    
    const float sx = static_cast<float>(screenWidth_);
    const float sy = static_cast<float>(screenHeight_);
    
    float cx = (x + w * 0.5f) * sx;
    float cy = (y + h * 0.5f) * sy;
    float hw = (w * 0.5f) * sx;
    float hh = (h * 0.5f) * sy;
    
    const float u1 = frame->u1, v1 = frame->v1;
    const float u2 = frame->u2, v2 = frame->v2;
    
    float cosR = std::cos(rotation);
    float sinR = std::sin(rotation);
    
    // Four corners with rotation
    Vec2 corners[4] = {
        {-hw, -hh}, {hw, -hh}, {hw, hh}, {-hw, hh}
    };
    
    for (int i = 0; i < 4; ++i) {
        float rx = corners[i].x * cosR - corners[i].y * sinR;
        float ry = corners[i].x * sinR + corners[i].y * cosR;
        float vx = cx + rx;
        float vy = cy + ry;
        
        float u = (corners[i].x < 0) ? u1 : u2;
        float v = (corners[i].y < 0) ? v2 : v1;
        
        vertices_.push_back({vx, vy, u, v, tint.r, tint.g, tint.b, tint.a});
    }
}

void SpriteBatch::end() {
    if (vertices_.empty()) return;
    
    glUseProgram(program_);
    glUniform2f(uResolution_, screenWidth_, screenHeight_);
    
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, vertices_.size() * sizeof(Vertex), vertices_.data(), GL_DYNAMIC_DRAW);
    
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(float) * 2));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(sizeof(float) * 4));
    
    glDrawArrays(GL_TRIANGLE_STRIP, 0, static_cast<GLsizei>(vertices_.size()));
    
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
    glDisableVertexAttribArray(2);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void SpriteBatch::shutdown() {
    if (vao_ != 0) glDeleteVertexArrays(1, &vao_);
    if (vbo_ != 0) glDeleteBuffers(1, &vbo_);
    if (program_ != 0) glDeleteProgram(program_);
}

GLuint TextureAtlas::loadTexture(int width, int height, const unsigned char* data) {
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    // Enable anti-aliasing
    glHint(GL_GENERATE_MIPMAP_HINT, GL_NICEST);
    
    return texture;
}

int TextureAtlas::addAtlas() {
    AtlasInfo info;
    atlases_.push_back(info);
    return static_cast<int>(atlases_.size()) - 1;
}

void TextureAtlas::createDefaultAtlas() {
    // Create main sprites atlas
    addAtlas();
}

void TextureAtlas::generateBadgeTextures() {
    // Would generate badge textures programmatically
}