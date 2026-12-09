# Tsunami Safe Spot and Remaining Island Area

The same flood simulation answers two questions. To find the largest island after a fixed number of frames, stop at that frame and measure the remaining groups of connected land. To find the safe spot, track when each land cell floods and choose one from the last group to flood.

## Representing the map

Every position has two values. Its terrain is either land (`1`) or water (`0`), and its height is a number. The height matters even after a land cell floods because the newly flooded cell can receive or transfer water. Cells are neighbors when they share an edge. Coordinates in this report are zero-based and written as (row, column).

## What happens in one frame

1. **Raise the water.** Increase the height of every existing water cell by one unit. Land heights stay as they were during this step.
2. **Flood low land.** Check land from left to right, row by row. Look for the highest adjacent water cell that was already water at the start of the frame. If it is at least two units higher than the land, combine their heights and split the total as evenly as possible. If the total is odd, give the extra unit to the newly flooded land. For example, water at height 9 and land at height 4 become water cells at heights 6 and 7. Each transfer affects the heights used for later checks. For equal-height water neighbors, the order is right, down, left, then up.
3. **Redistribute water.** Whenever two neighboring water cells differ by two or more units, the higher cell gives one unit to the lower cell. Continue until every neighboring pair of water cells differs by at most one. This can send water through several cells and includes newly flooded cells. Those cells can flood other land starting in the next frame.

Flooding and redistribution both preserve the sum of the heights. The initial rise is the step that adds height. During redistribution, each transfer reduces the sum of the squared water heights. That sum is a nonnegative integer, so redistribution eventually settles.

## Finding the largest island

After the requested number of frames, start at any uncounted land cell and explore all the land reachable by moving up, down, left, or right. Count each cell once. This gives the area of one island. Repeat for the remaining uncounted land and keep the largest area. A breadth-first or depth-first search gives the same count. If every cell is water, the largest area is zero.

## Finding the safe spot

Record the frame in which each land cell first becomes water. The safe spot is the cell with the latest flood frame. If several cells flood in that frame, choose the first in row-major order. A map with no water keeps all its land indefinitely, so choose its first land cell. A map with no land has no safe spot, represented by `(-1, -1)`.

## Worked example

The map begins with six connected land cells. Each entry below gives the terrain and height at that position.

| Starting map | Column 0 | Column 1 | Column 2 |
|---|---|---|---|
| Row 0 | Water 6 | Land 9 | Land 2 |
| Row 1 | Water 5 | Land 4 | Land 1 |
| Row 2 | Water 4 | Land 5 | Land 3 |

During frame 1, the water at `(1, 0)` rises from 5 to 6. That puts it two units above the center land cell at height 4. It gives one unit to the center, making both cells water at height 5. The upper-left water cell then gives one unit to the middle-left water cell, changing their heights from 7 and 5 to 6 and 6.

| After frame 1 | Column 0 | Column 1 | Column 2 |
|---|---|---|---|
| Row 0 | Water 6 | Land 9 | Land 2 |
| Row 1 | Water 6 | Water 5 | Land 1 |
| Row 2 | Water 5 | Land 5 | Land 3 |

The five remaining land cells still form one island. After frame 2, they have split into two islands of two cells each. After frame 4, only the height-9 cell at `(0, 1)` remains. It stays dry through frame 6 and floods during frame 7, making it the safe spot.

These results describe the specified grid model. The four-neighbor rule and the order of flood checks and redistribution determine the sequence.
