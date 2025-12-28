#include "Math.h"

namespace util {

void PosDim::setPos(Vec2F pos) {
    x = pos.x;
    y = pos.y;
}

void PosDim::setDim(Vec2F dim) {
    x = dim.x;
    y = dim.y;
}

const Vec2F PosDim::anchorVec(Anchor a) const {
    return a == Anchor::LEFT           ? Vec2F{0, h / 2}
           : a == Anchor::RIGHT        ? Vec2F{w, h / 2}
           : a == Anchor::TOP          ? Vec2F{w / 2, 0}
           : a == Anchor::BOTTOM       ? Vec2F{w / 2, h}
           : a == Anchor::TOP_LEFT     ? Vec2F{0}
           : a == Anchor::TOP_RIGHT    ? Vec2F{w, 0}
           : a == Anchor::BOTTOM_LEFT  ? Vec2F{0, h}
           : a == Anchor::BOTTOM_RIGHT ? Vec2F{w, h}
                                       : Vec2F{w / 2, h / 2};
}


std::ostream& operator<<(std::ostream& outs, const Vec2F& v) {
    return outs << "(" << v.x << ", " << v.y << ")";
}

std::ostream& operator<<(std::ostream& outs, const PosDim& p) {
    return outs << "[" << p.pos() << ", " << p.dim() << "]";
}


bool isBetweenExclusive(float a, float x, float b) { return (a - x) * (b - x) < 0; }
bool isBetweenInclusive(float a, float x, float b) { return (a - x) * (b - x) <= 0; }

}

