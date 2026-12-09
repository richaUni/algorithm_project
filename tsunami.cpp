#include <algorithm>
#include <array>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

using Grid = std::vector<std::vector<int>>;
using Position = std::pair<int, int>;

namespace {

const std::array<Position, 4> directions{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};

template <typename Visit>
void forEachNeighbor(const Grid& grid, Position cell, Visit visit)
{
    for (const auto& offset : directions) {
        const int row = cell.first + offset.first;
        const int col = cell.second + offset.second;
        if (row >= 0 && row < static_cast<int>(grid.size()) &&
            col >= 0 && col < static_cast<int>(grid[row].size())) {
            visit(row, col);
        }
    }
}

void validateMap(const Grid& grid, const Grid& height)
{
    if (grid.size() != height.size()) {
        throw std::invalid_argument("Grid and height map must have matching dimensions");
    }

    for (std::size_t row = 0; row < grid.size(); ++row) {
        if (grid[row].size() != grid.front().size() ||
            grid[row].size() != height[row].size()) {
            throw std::invalid_argument("Grid and height map must be matching rectangles");
        }
    }
}

void advanceFrame(Grid& grid, Grid& height, Position* lastFlooded);

int maxIslandArea(const Grid& grid)
{
    Grid remaining = grid;
    int maxArea = 0;
    for (int row = 0; row < static_cast<int>(remaining.size()); ++row) {
        for (int col = 0; col < static_cast<int>(remaining[row].size()); ++col) {
            if (remaining[row][col] != 1) {
                continue;
            }

            std::queue<Position> pending;
            pending.emplace(row, col);
            remaining[row][col] = 0;
            int area = 0;
            while (!pending.empty()) {
                const Position cell = pending.front();
                pending.pop();
                ++area;
                forEachNeighbor(remaining, cell, [&](int r, int c) {
                    if (remaining[r][c] == 1) {
                        remaining[r][c] = 0;
                        pending.emplace(r, c);
                    }
                });
            }
            maxArea = std::max(maxArea, area);
        }
    }
    return maxArea;
}

} // namespace

void tsunami(Grid& grid, Grid& height, int alpha = 1)
{
    for (std::size_t row = 0; row < grid.size(); ++row) {
        for (std::size_t col = 0; col < grid[row].size(); ++col) {
            if (grid[row][col] == 0) {
                const long long risen = static_cast<long long>(height[row][col]) + alpha;
                if (risen > std::numeric_limits<int>::max() ||
                    risen < std::numeric_limits<int>::min()) {
                    throw std::overflow_error("Water height is outside the int range");
                }
                height[row][col] = static_cast<int>(risen);
            }
        }
    }
}

namespace {

void floodLand(Grid& grid, Grid& height, Position* lastFlooded,
               std::queue<Position>* pending)
{
    const Grid initialTerrain = grid;
    for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
        for (int col = 0; col < static_cast<int>(grid[row].size()); ++col) {
            if (initialTerrain[row][col] != 1) {
                if (pending && initialTerrain[row][col] == 0) {
                    pending->emplace(row, col);
                }
                continue;
            }

            Position donor{-1, -1};
            forEachNeighbor(grid, {row, col}, [&](int r, int c) {
                if (initialTerrain[r][c] == 0 &&
                    (donor.first == -1 || height[r][c] > height[donor.first][donor.second])) {
                    donor = {r, c};
                }
            });

            if (donor.first == -1 ||
                static_cast<long long>(height[donor.first][donor.second]) - height[row][col] < 2) {
                continue;
            }

            const long long total = static_cast<long long>(height[donor.first][donor.second])
                                  + height[row][col];
            // Round the donor's share down so the newly flooded land gets any extra unit.
            const long long donorShare = total / 2 - (total % 2 < 0);
            height[donor.first][donor.second] = static_cast<int>(donorShare);
            height[row][col] = static_cast<int>(total - donorShare);
            grid[row][col] = 0;
            if (pending) {
                pending->emplace(row, col);
            }
            // The first cell in row-major order wins a tie within this frame.
            if (lastFlooded && lastFlooded->first == -1) {
                *lastFlooded = {row, col};
            }
        }
    }
}

} // namespace

void eatLand(Grid& grid, Grid& height)
{
    floodLand(grid, height, nullptr, nullptr);
}

namespace {

void redistributeWater(const Grid& grid, Grid& height, std::queue<Position>& pending)
{
    while (!pending.empty()) {
        const Position cell = pending.front();
        pending.pop();
        int& current = height[cell.first][cell.second];

        forEachNeighbor(grid, cell, [&](int r, int c) {
            if (grid[r][c] != 0) {
                return;
            }

            int& neighbor = height[r][c];
            const long long difference = static_cast<long long>(current) - neighbor;
            if (difference >= 2) {
                --current;
                ++neighbor;
            } else if (difference <= -2) {
                ++current;
                --neighbor;
            } else {
                return;
            }

            // A transfer can make either endpoint eligible to transfer again.
            pending.push(cell);
            pending.emplace(r, c);
        });
    }
}

void advanceFrame(Grid& grid, Grid& height, Position* lastFlooded)
{
    tsunami(grid, height);
    std::queue<Position> pending;
    floodLand(grid, height, lastFlooded, &pending);
    redistributeWater(grid, height, pending);
}

} // namespace

void waterDistribution(Grid& grid, Grid& height)
{
    std::queue<Position> pending;
    for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
        for (int col = 0; col < static_cast<int>(grid[row].size()); ++col) {
            if (grid[row][col] == 0) {
                pending.emplace(row, col);
            }
        }
    }

    redistributeWater(grid, height, pending);
}

int brute_force_maxArea_after(Grid& grid, Grid& height, int n)
{
    validateMap(grid, height);
    if (n < 0) {
        throw std::invalid_argument("Frame count must be nonnegative");
    }

    for (int frame = 0; frame < n; ++frame) {
        advanceFrame(grid, height, nullptr);
    }
    return maxIslandArea(grid);
}

// Coordinates are zero-based. Return {-1, -1} if the map starts without land.
Position safe_spot(Grid grid, Grid height)
{
    validateMap(grid, height);
    Position firstLand{-1, -1};
    int remaining = 0;
    bool hasWater = false;
    for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
        for (int col = 0; col < static_cast<int>(grid[row].size()); ++col) {
            if (grid[row][col] == 0) {
                hasWater = true;
            } else if (grid[row][col] == 1) {
                if (remaining == 0) {
                    firstLand = {row, col};
                }
                ++remaining;
            }
        }
    }

    // Without water, every land cell survives indefinitely.
    if (!hasWater || remaining == 0) {
        return firstLand;
    }

    Position lastSurvivor = firstLand;
    while (remaining > 0) {
        Position firstFlooded{-1, -1};
        advanceFrame(grid, height, &firstFlooded);
        if (firstFlooded.first != -1) {
            lastSurvivor = firstFlooded;
            remaining = 0;
            for (const auto& row : grid) {
                remaining += static_cast<int>(std::count(row.begin(), row.end(), 1));
            }
        }
    }
    return lastSurvivor;
}

int main()
{
    Grid grid{
        {0, 1, 1},
        {0, 1, 1},
        {0, 1, 1}
    };
    Grid height{
        {6, 9, 2},
        {5, 4, 1},
        {4, 5, 3}
    };
    const int frames = 1;

    const auto printMap = [](const Grid& terrain, const Grid& heights) {
        std::cout << "Land/water (1 = land, 0 = water)    Heights\n";
        for (std::size_t row = 0; row < terrain.size(); ++row) {
            for (int cell : terrain[row]) {
                std::cout << cell << ' ';
            }
            const std::size_t terrainWidth = 2 * terrain[row].size();
            const std::size_t spacing = terrainWidth < 35 ? 35 - terrainWidth : 4;
            for (std::size_t i = 0; i < spacing; ++i) {
                std::cout << ' ';
            }
            for (int elevation : heights[row]) {
                std::cout << elevation << ' ';
            }
            std::cout << '\n';
        }
    };

    std::cout << "Before flooding\n";
    printMap(grid, height);

    const Position spot = safe_spot(grid, height);
    const int area = brute_force_maxArea_after(grid, height, frames);

    std::cout << "\nMap after " << frames << " frame(s):\n";
    printMap(grid, height);
    std::cout << '\n';

    std::cout << "Safe spot (row, column): (" << spot.first << ", " << spot.second << ")\n";
    std::cout << "Largest island area after " << frames << " frame(s): " << area << '\n';
}
