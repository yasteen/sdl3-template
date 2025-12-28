#pragma once

#include <SDL3/SDL_rect.h>
#include <ostream>

namespace util {

typedef uint8_t U8;
typedef uint16_t U16;
typedef uint32_t U32;

enum class Anchor {
    LEFT,
    RIGHT,
    TOP,
    BOTTOM,
    TOP_LEFT,
    TOP_RIGHT,
    BOTTOM_LEFT,
    BOTTOM_RIGHT,
    CENTER,
};

struct Vec2F : public SDL_FPoint {
    Vec2F operator+(const Vec2F& other) const { return Vec2F(x + other.x, y + other.y); }
    Vec2F operator-() const { return Vec2F(-x, -y); }
    Vec2F operator-(const Vec2F& other) const { return Vec2F(x - other.x, y - other.y); }
    Vec2F operator*(const float other) const { return Vec2F(other * x, other * y); }
    Vec2F operator*(const Vec2F other) const { return Vec2F(other.x * x, other.y * y); }
    Vec2F operator/(const float other) const { return Vec2F(x / other, y / other); }
    bool operator==(const Vec2F& other) const { return x == other.x && y == other.y; }
    const float dot(const Vec2F& other) { return x * other.x + y * other.y; }

    const Vec2F xVec() const { return Vec2F{x, 0}; }
    const Vec2F yVec() const { return Vec2F{0, y}; }

    static const SDL_FRect frect(const Vec2F& pos, const Vec2F& dim) {
        return SDL_FRect{pos.x, pos.y, dim.x, dim.y};
    }
    static const SDL_Rect rect(const Vec2F& pos, const Vec2F& dim) {
        return SDL_Rect{(int)pos.x, (int)pos.y, (int)dim.x, (int)dim.y};
    }
    static const Vec2F xVec(float v) { return Vec2F{v, 0}; }
    static const Vec2F yVec(float v) { return Vec2F{0, v}; }

    Vec2F(float a) : Vec2F{a, a} {}
    Vec2F(float x, float y) : SDL_FPoint{x, y} {}
};

struct PosDim : public SDL_FRect {
  public:
    const inline Vec2F pos() const { return {x, y}; }
    const inline Vec2F dim() const { return {w, h}; }

    void setPos(Vec2F pos);
    void setDim(Vec2F dim);

    const inline Vec2F xVec() const { return Vec2F{x, 0}; }
    const inline Vec2F yVec() const { return Vec2F{0, y}; }
    const inline Vec2F wVec() const { return Vec2F{w, 0}; }
    const inline Vec2F hVec() const { return Vec2F{0, h}; }

    const Vec2F anchorVec(Anchor a) const;

    PosDim(float x, float y, float w, float h) : SDL_FRect{x, y, w, h} {}
    PosDim(Vec2F pos, Vec2F dim) : SDL_FRect{pos.x, pos.y, dim.x, dim.y} {}
};

std::ostream& operator<<(std::ostream& outs, const Vec2F& v);
std::ostream& operator<<(std::ostream& outs, const PosDim& v);

bool isBetweenExclusive(float a, float x, float b);
bool isBetweenInclusive(float a, float x, float b);

}

