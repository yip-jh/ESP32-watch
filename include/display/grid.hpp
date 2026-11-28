#pragma once
#include "display/anchor.hpp"
#include "display/xywh.hpp"

#include <algorithm>

/// A grid defined by a bounding box and a row/column count.
/// For best results use row/column counts that perfectly divide the bounding box dimensions.
class Grid {
private:
    BoundingBox boundingBox {{0, 0}, {0, 0}};
    int rows {1}; ///< Minimum 1
    int cols {1}; ///< Minimum 1

public:
    Grid(BoundingBox box, int rowCount = 1, int colCount = 1) :
        boundingBox {box},
        rows {std::max(1, rowCount)},
        cols {std::max(1, colCount)} {}

    /// Set this grid's row and column count
    void setSize(int rowCount, int colCount) {
        rows = std::max(1, rowCount);
        cols = std::max(1, colCount);
    }

    /// Set this grid's bounding box
    void setBoundingBox(BoundingBox box) {
        boundingBox = box;
    }

    Dimensions getCellDimensions() const {
        return {
            boundingBox.dimensions.w / cols,
            boundingBox.dimensions.h / rows,
        };
    }

    /// Get a coordinate corresponding to an anchor point of a grid cell.
    Point getPoint(int rowIndex, int colIndex, Anchor::Mode anchor) const {
        // Clamp indexes
        rowIndex = std::clamp(rowIndex, 0, rows - 1);
        colIndex = std::clamp(colIndex, 0, cols - 1);

        // Get cell origin
        const Dimensions cellDimensions = getCellDimensions();

        const Offset offset {
            cellDimensions.w * colIndex,
            cellDimensions.h * rowIndex,
        };
        const Point cellOrigin = boundingBox.origin + offset;

        return Anchor::fromBoundingBox(anchor, {cellOrigin, cellDimensions}).point;
    }

    /// Create a new grid in the cell at `rowIndex, colIndex` of this grid,
    /// with size `rowCount`, `colCount`.
    Grid createSubGrid(int rowIndex, int colIndex, int rowCount, int colCount) const {
        const BoundingBox cell {getPoint(rowIndex, colIndex, Anchor::Mode::TOP_LEFT), getCellDimensions()};
        return Grid {
            cell,
            rowCount,
            colCount,
        };
    }
};
