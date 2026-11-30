#pragma once
#include "display/anchor.hpp"
#include "display/xywh.hpp"

/// A grid defined by a bounding box and a row/column count.
class Grid {
private:
    BoundingBox box {{0, 0}, {0, 0}};
    int rows {1}; ///< Minimum 1, maximum screen height pixels
    int cols {1}; ///< Minimum 1, maximum screen width pixels

    static int clampRowCount(int rowCount);
    static int clampColCount(int colCount);

    int clampRowIndex(int rowIndex) const;
    int clampColIndex(int colIndex) const;

    /// Get the number of items at slot index `index` after an even distribution of
    /// `items` items into `slots` slots with a maximum difference of 1 between slots.
    static int getDistributed(int items, int slots, int index);

public:
    /// Constructor
    Grid(BoundingBox box, int rowCount = 1, int colCount = 1);

    /// Set this grid's row and column count
    void setSize(int rowCount, int colCount);

    /// Set this grid's bounding box
    void setBoundingBox(BoundingBox boundingBox);

    /// Get a cell's bounding box
    BoundingBox getCellBox(int rowIndex, int colIndex) const;

    /// Get a coordinate corresponding to an anchor point of a grid cell.
    Point getPoint(int rowIndex, int colIndex, Anchor::Mode anchor = Anchor::Mode::TOP_LEFT) const;

    /// Create a new grid in the cell at `rowIndex, colIndex` of this grid,
    /// with size `rowCount`, `colCount`.
    Grid createSubGrid(int rowIndex, int colIndex, int rowCount = 1, int colCount = 1) const;

    /// Create a new grid from an inclusive range of cells within the current grid,
    /// with size `rowCount`, `colCount`.
    Grid createSubGrid(
        int rowStartIndex, int rowEndIndex, int colStartIndex, int colEndIndex, int rowCount, int colCount) const;
};
