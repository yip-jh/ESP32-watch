#pragma once
#include "display/xywh.hpp"

/// Describes where a point sits relative to an object's bounding box so objects can be positioned
/// relative to the edges, corners or center.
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

    /// The coordinates of the anchor point.
    Point point {0, 0};
    /// The position of the anchor point relative to an object's bounding box.
    Mode mode {Mode::TOP_LEFT};
    /// An optional x,y offset applied to the returned origin in `getOrigin`
    Margin margin {0, 0};

    /// Get an origin point for an object within a bounding box `dims` from the given anchor
    /// to use as a cursor position for drawing objects.
    static Point getOrigin(Anchor anchor, Dimensions dims) {
        auto getXOffset = [&]() {
            switch (anchor.mode) {
                case Anchor::Mode::TOP_LEFT:
                case Anchor::Mode::LEFT:
                case Anchor::Mode::BOTTOM_LEFT:  return anchor.margin.x;
                case Anchor::Mode::TOP:
                case Anchor::Mode::CENTER:
                case Anchor::Mode::BOTTOM:       return -dims.w / 2;
                case Anchor::Mode::RIGHT:
                case Anchor::Mode::TOP_RIGHT:
                case Anchor::Mode::BOTTOM_RIGHT: return -dims.w - anchor.margin.x;
            }
            return 0;
        };

        auto getYOffset = [&]() {
            switch (anchor.mode) {
                case Anchor::Mode::TOP_LEFT:
                case Anchor::Mode::TOP:
                case Anchor::Mode::TOP_RIGHT:    return anchor.margin.y;
                case Anchor::Mode::LEFT:
                case Anchor::Mode::CENTER:
                case Anchor::Mode::RIGHT:        return -dims.h / 2;
                case Anchor::Mode::BOTTOM_LEFT:
                case Anchor::Mode::BOTTOM:
                case Anchor::Mode::BOTTOM_RIGHT: return -dims.h - anchor.margin.y;
            }
            return 0;
        };

        const Offset offset = {getXOffset(), getYOffset()};
        return anchor.point + offset;
    }

    /// Get the anchor point at the specified position defined by `mode`
    /// for a bounding box of dimension `dims` drawn at the specified top-left corner.
    /// Margin is zero.
    static Anchor fromBoundingBox(Anchor::Mode mode, BoundingBox box) {
        const Offset offset = getOrigin({{0, 0}, mode}, box.dimensions);
        return {box.origin - offset, mode};
    }
};
