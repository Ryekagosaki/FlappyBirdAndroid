#pragma once

#include <GLES3/gl3.h>
#include <string>
#include <unordered_map>
#include <vector>
#include "MathTypes.h"

class TextureAtlas {
public:
    struct Frame {
        float u1, v1, u2, v2;
        float width, height;
    };

    struct AtlasInfo {
        GLuint textureId = 0;
        int width = 0;
        int height = 0;
        std::unordered_map<std::string, Frame> frames;
        std::unordered_map<std::string, int> frameIds;
    };

    void loadFromFile(const std::string& filename);
    void loadFromData(const unsigned char* data, int width, int height, int channels);
    void bind(int atlasId = 0) const;
    void unbind() const;

    const Frame* getFrame(const std::string& name, int atlasId = 0) const;
    const Frame* getFrame(int frameId, int atlasId = 0) const;
    int getFrameId(const std::string& name, int atlasId = 0) const;

    void createDefaultAtlas();
    void generateBadgeTextures();

    int addAtlas();
    int atlasCount() const { return static_cast<int>(atlases_.size()); }

private:
    std::vector<AtlasInfo> atlases_;

    GLuint loadTexture(int width, int height, const unsigned char* data);
    void generateBadgeAtlas(int atlasId);
};

class SpriteBatch {
public:
    struct Vertex {
        float x, y;
        float u, v;
        float r, g, b, a;
    };

    void init();
    void begin();
    void drawSprite(float x, float y, float w, float h, const TextureAtlas::Frame* frame, const Color& tint);
    void drawSpriteRotated(float x, float y, float w, float h, float rotation, const TextureAtlas::Frame* frame, const Color& tint);
    void end();
    void shutdown();
    void resize(int width, int height);

private:
    GLuint program_ = 0;
    GLuint vbo_ = 0;
    GLuint vao_ = 0;
    GLint uResolution_ = -1;
    GLint uTexture_ = -1;
    std::vector<Vertex> vertices_;
    int screenWidth_ = 1;
    int screenHeight_ = 1;

    void createShaders();
};