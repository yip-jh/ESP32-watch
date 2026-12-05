#pragma once
#include "data/geometry.hpp"
#include "other/config.hpp"

/// A grid defined by a bounding box and a row/column count.
class Grid {
private:
    Box box;      ///< Grid bounding box
    int rows {1}; ///< Minimum 1, maximum screen height pixels
    int cols {1}; ///< Minimum 1, maximum screen width pixels

    static int clampRowCount(int rowCount); ///< Clamps between 1 and screen height pixel count.
    static int clampColCount(int colCount); ///< Clamps between 1 and screen width pixel count.

    int clampRowIndex(int rowIndex) const; ///< Clamps to a valid row index for this grid.
    int clampColIndex(int colIndex) const; ///< Clamps to a valid column index for this grid.

    /// Simulate a distribution of `items` items into `slots` slots,
    /// then get the number of items at slot `index`.
    static int getDistributedAt(int items, int slots, int index);

    int getCellWidthAt(int index) const;
    int getCellHeightAt(int index) const;

    Grid(Box b) : box {b} {};

public:
    /// Creates a grid from a bounding box.
    static Grid from(Box b) { return Grid {b}; }

    static Grid fromScreen() {
        return Grid::from(Box {
            Origin {0, 0},
            Dimensions {config::TFT_WIDTH, config::TFT_HEIGHT},
        });
    }

    /// Set this grid's row count (clamped to a safe value). Returns this grid.
    Grid& setRows(int rowCount);

    /// Set this grid's column count (clamped to a safe value). Returns this grid.
    Grid& setCols(int colCount);

    /// Get this grid's bounding box.
    Box getBox() const;

    /// Get this grid's row count.
    int getRows() const;

    /// Get this grid's column count.
    int getCols() const;

    /// Returns the cell at `rowIndex` and `colIndex` of this grid,
    /// in the form of a new grid with 1 row and 1 column.
    Grid getCell(int rowIndex, int colIndex) const;

    /// Returns the cells from the row and column range in this grid,
    /// in the form of a new grid with rows and columns equivalent to the constituent cells.
    Grid getCells(int rowStartIndex, int colStartIndex, int rowEndIndex, int colEndIndex) const;
};
