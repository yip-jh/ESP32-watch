#pragma once
#include "display/xywh.hpp"

/// Consists of a point and a mode describing the positioning of that point relative to an object
struct Anchor {
public:
    enum class Mode {
        TOP_LEFT,
        TOP,
        TOP_RIGHT,
        LEFT,
        CENTER,
        RIGHT,
        BOTTOM_LEFT,
        BOTTOM,
        BOTTOM_RIGHT,
    };

    Point point {};
    Mode mode;

    /// Get the top left point of a rectangle of dimension `dims` from the given anchor
    static Point getOrigin(Anchor anchor, Dimensions dims) {
        auto getXOffset = [&]() {
            switch (anchor.mode) {
                case Anchor::Mode::TOP_LEFT:
                case Anchor::Mode::LEFT:
                case Anchor::Mode::BOTTOM_LEFT:  return 0;
                case Anchor::Mode::TOP:
                case Anchor::Mode::CENTER:
                case Anchor::Mode::BOTTOM:       return -dims.w / 2;
                case Anchor::Mode::RIGHT:
                case Anchor::Mode::TOP_RIGHT:
                case Anchor::Mode::BOTTOM_RIGHT: return -dims.w;
            }
            return 0;
        };

        auto getYOffset = [&]() {
            switch (anchor.mode) {
                case Anchor::Mode::TOP_LEFT:
                case Anchor::Mode::TOP:
                case Anchor::Mode::TOP_RIGHT:    return 0;
                case Anchor::Mode::LEFT:
                case Anchor::Mode::CENTER:
                case Anchor::Mode::RIGHT:        return -dims.h / 2;
                case Anchor::Mode::BOTTOM_LEFT:
                case Anchor::Mode::BOTTOM:
                case Anchor::Mode::BOTTOM_RIGHT: return -dims.h;
            }
            return 0;
        };

        const Offset offset = {getXOffset(), getYOffset()};
        return anchor.point + offset;
    }

    /// Get the anchor point of the specified mode for a bounding box of dimension
    /// `dims` and the specified top-left corner.
    static Anchor fromBoundingBox(Anchor::Mode mode, BoundingBox box) {
        const Offset offset = getOrigin({{0, 0}, mode}, box.dimensions);
        return {box.origin - offset, mode};
    }
};
