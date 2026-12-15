#pragma once

#include <vector>

#include <glm/vec3.hpp>

#define GRID_ROWS           ( 550u )
#define GRID_COLUMNS        ( 550u )
#define GRID_NUM_ELEMENTS   ( GRID_ROWS * GRID_COLUMNS )

// Forward declare the class so a Particle data member can be declared.
class Particle;

struct Cell
{
public:
    Cell(int x, int y): x(x), y(y) {}
    Cell left()       const;
    Cell right()      const;
    Cell up()         const;
    Cell up_right()   const;
    Cell up_left()    const;
    Cell down()       const;
    Cell down_right() const;
    Cell down_left()  const;

public:
    int x, y;
};


class Grid
{
private:
    // [0][0] stores the particle at the bottom-left corner of the window.
    // The interpretation of the matrix can be thought of like so [x][y],
    // where increases in x stores something farther to the right and 
    // increases in y stores something that is ascending.
    Particle* grid[GRID_ROWS][GRID_COLUMNS];

    bool is_within_bounds(const int x, const int y);

public:
    Grid();
    ~Grid();
    Grid(const Grid& other)           = delete;
    Grid(Grid&& other)                = delete;
    Grid operator=(const Grid& other) = delete;
    Grid operator=(Grid&& other)      = delete;

    // Returns the item at the position specified.
    Particle* & at(const int i, const int j);
    Particle* & at(const Cell cell);

    void insert(const int x, const int y, Particle* particle);
    void insert(const Cell cell, Particle* particle);
    void remove(const int x, const int y);

    // Returns the number of items in the grid.
    int count() const;

    bool is_cell_empty(const int i, const int j) const;
    bool is_cell_empty(Cell cell);

    // Moves the cell to the destination or as close
    // as possible if there are any filled cells inbetween.
    // Returns the new location of the cell that is moved.
    void move_cell_left_until_blocked(Cell cell, const int times);

    // Moves the cell to the destination or as close
    // as possible if there are any filled cells inbetween.
    // Returns the new location of the cell that is moved.
    void move_cell_right_until_blocked(Cell cell, const int times);

    // Swaps the values in both positions specified.
    void swap(const int i1, const int j1, const int i2, const int j2);

    // Swaps the values in both cells specified.
    void swap(const Cell cell1, const Cell cell2);

    // This should be called once per frame to ensure
    // the particles are only updated once per frame.
    void reset_has_been_drawn_flags();

    // Frees all the stored pointers.
    // This can "clear" the data from the window.
    void clear();
};


// Drawing
//==============================================================================

// Convert from the grid with the ranges [0, ROWS] and [0, COLUMNS] to ndc.
// Opengl expects vertices between [-1, 1] and a y-axis pointing up.
glm::vec3 grid_to_ndc(int i, int j, const int width, const int height);


// Insertion 
//==============================================================================

void plot(Cell cell, const int amount, std::vector<Particle*> &particles);
void plot_1x1(Cell cell, Particle* &particle);
void plot_2x2(Cell cell, std::vector<Particle*> &particles);
void plot_4x4(Cell cell, std::vector<Particle*> &particles);
