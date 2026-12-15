#include "particleMgr.hpp"
#include "random.hpp"


//==============================================================================
// Particle Rules
//==============================================================================


// Sand Particle
//==============================================================================
const std::string SandParticle::name = "Sand";

void SandParticle::update(const int i, const int j, Grid& grid) {
    Cell cell(i, j);

    if(j > 0 && grid.is_cell_empty(cell.down())) {
        grid.swap(cell, cell.down());
    }
    else if(j > 0 && i > 0 && grid.is_cell_empty(cell.down_left())) {
        grid.swap(cell, cell.down_left());
    }
    else if(j > 0 && i < GRID_COLUMNS-1 && grid.is_cell_empty(cell.down_right())) {
        grid.swap(cell, cell.down_right());
    }

    constexpr int MOVE_LEFT = 0;
    const int MOVEMENT_DIRECTION = gen_random_num(0, 1);

    if(MOVEMENT_DIRECTION == MOVE_LEFT) {
        if(j > 0 && i > 0 && !grid.is_cell_empty(cell.down_left()) && grid.at(cell.down_left())->is_affected_by(PARTICLE_SAND)) {
            grid.swap(cell, cell.down_left());
        }
    }
    // Move right.
    else {
        if(j > 0 && i < GRID_COLUMNS-1 && !grid.is_cell_empty(cell.down_right()) && grid.at(cell.down_right())->is_affected_by(PARTICLE_SAND)) {
            grid.swap(cell, cell.down_right());
        }
    }
}

bool SandParticle::is_affected_by(const int particle_id) const {
    return false;
}

void SandParticle::interact_with(const int particle_id, Cell cell, Grid& grid) const {
    switch(particle_id) {
        default: {
        }
    }
}

Color3 SandParticle::get_color() const {
    return Color3(0.79f, 0.74f, 0.58f); 
}


// Water Particle
//==============================================================================
const std::string WaterParticle::name = "Water";

void WaterParticle::update(const int i, const int j, Grid& grid) {
    Cell curr_cell(i, j);

    constexpr int MOVE_RIGHT = 1;
    const int MOVE_DIRECTION = gen_random_num(0, MOVE_RIGHT);

    // Move particle down one block if nothing is there
    if(j > 0 && grid.is_cell_empty(curr_cell.down())) {
        grid.swap(curr_cell, curr_cell.down());
    }
    // Move particle down and left by one block if nothing is there
    else if(i > 0 && j > 0 && grid.is_cell_empty(curr_cell.down_left())) {
        grid.swap(curr_cell, curr_cell.down_left());
    }
    // Move particle down and right by one block if nothing is there
    else if(i < GRID_ROWS-1 && j > 0 && grid.is_cell_empty(curr_cell.down_right())) {
        grid.swap(curr_cell, curr_cell.down_right());
    }
    // Move particle left if nothing is there
    else if(i-get_dispersion_rate() > 0 && MOVE_DIRECTION != MOVE_RIGHT) {
        grid.move_cell_left_until_blocked(Cell(i, j), get_dispersion_rate());
    }
    // Move particle right if nothing is there
    else if(i+get_dispersion_rate() < GRID_ROWS && MOVE_DIRECTION == MOVE_RIGHT) {
        grid.move_cell_right_until_blocked(Cell(i, j), get_dispersion_rate());
    }
}

bool WaterParticle::is_affected_by(const int particle_id) const {
    switch(particle_id) {
        case PARTICLE_FIRE: {
            return true;
        }
        // Temporary until I figure out how
        // to distinguish the difference between a particle interaction
        // that affects movement vs something that is a conversion.
        case PARTICLE_SAND: {
            return true;
        }
        default: {
            return false;
        }
    }
}

void WaterParticle::interact_with(const int particle_id, Cell cell, Grid& grid) const {
    switch(particle_id) {
        case PARTICLE_FIRE: {
            delete grid.at(cell);
            Particle* particle = new SteamParticle();
            grid.at(cell) = particle;
            break;
        }
        default: {

        }
    }
}

Color3 WaterParticle::get_color() const {
    return Color3(0.0f, 0.0f, 1.0f);
}

int WaterParticle::get_dispersion_rate() const {
    return 5;
}


// Wall Particle
//==============================================================================
const std::string WallParticle::name = "Wall";

void WallParticle::update(const int i, const int j, Grid& grid) {
    // The WallParticle doesn't move.
}

bool WallParticle::is_affected_by(const int particle_id) const {
    return false;
}

void WallParticle::interact_with(const int particle_id, Cell cell, Grid& grid) const {
    switch(particle_id) {
        default: {

        }
    }
}

Color3 WallParticle::get_color() const {
    //return Color3(0.1f, 0.1f, 0.1f); 
    return Color3(1.0f, 1.0f, 1.0f); 
}


// Smoke Particle
//==============================================================================
const std::string SmokeParticle::name = "Smoke";

void SmokeParticle::update(const int i, const int j, Grid& grid) {
    Cell curr_cell(i, j);
    m_lifetime_left--;

    if(m_lifetime_left <= 0) {
        grid.remove(curr_cell.x, curr_cell.y);
        return;
    }

    const Direction direction = gen_random_weighted_vertical_direction(80, 10, 10);

    if(j < GRID_COLUMNS-1 && grid.is_cell_empty(curr_cell.up()) && direction == Direction::UP) {
        grid.swap(curr_cell, curr_cell.up());
    }
    else if(i > 0 && j < GRID_COLUMNS-1 && grid.is_cell_empty(curr_cell.up_left()) && direction == Direction::UP_LEFT) {
        grid.swap(curr_cell, curr_cell.up_left());
    }
    else if(i < GRID_ROWS-1 && j < GRID_COLUMNS-1 && grid.is_cell_empty(curr_cell.up_right()) && direction == Direction::UP_RIGHT) {
        grid.swap(curr_cell, curr_cell.up_right());
    }
    else if(i > 0 && grid.is_cell_empty(curr_cell.left())) {
        grid.swap(curr_cell, curr_cell.left());
    }
    else if(i < GRID_ROWS-1 && grid.is_cell_empty(curr_cell.right())) {
        grid.swap(curr_cell, curr_cell.right());
    }
}

bool SmokeParticle::is_affected_by(const int particle_id) const {
    return false;
}

void SmokeParticle::interact_with(const int particle_id, Cell cell, Grid& grid) const {
    switch(particle_id) {
        default: {

        }
    }
}

Color3 SmokeParticle::get_color() const {
    return Color3(0.4f, 0.4f, 0.4f); 
}


// Wood Particle
//==============================================================================
const std::string WoodParticle::name = "Wood";

void WoodParticle::update(const int i, const int j, Grid& grid) {
    // The WoodParticle doesn't move.
}

bool WoodParticle::is_affected_by(const int particle_id) const {
    switch(particle_id) {
        case PARTICLE_FIRE: {
            return true;
        }
        default: {
            return false;
        }
    }
}

void WoodParticle::interact_with(const int particle_id, Cell cell, Grid& grid) const {
    switch(particle_id) {
        case PARTICLE_FIRE: {
            delete grid.at(cell);
            Particle* particle = new FireParticle();
            grid.at(cell) = particle;

            if(grid.is_cell_empty(cell.up())) {
                grid.at(cell.up()) = new SmokeParticle();
            }
            break;
        }
        default: {

        }
    }
}

Color3 WoodParticle::get_color() const {
    return Color3(0.59f, 0.29f, 0.0f); 
}


// Fire Particle
//==============================================================================
const std::string FireParticle::name = "Fire";

void FireParticle::update(const int i, const int j, Grid& grid) {
    Cell curr_cell(i, j);
    lifetime_left_--;

    if(lifetime_left_ <= 0) {
        delete grid.at(i, j);
        grid.at(i, j) = NULL;
        return;
    }

    int flame_expansion_chance = gen_random_num(1, 100);
    constexpr int THRESHOLD = 90;

    if(flame_expansion_chance > THRESHOLD) {
        if(j < GRID_COLUMNS-1 && i < GRID_ROWS-1 && grid.is_cell_empty(curr_cell.up_right())) {
            grid.at(i + 1, j + 1) = new FireParticle();
        }
        else if(j < GRID_COLUMNS-1 && i > 0 && grid.is_cell_empty(curr_cell.up_left())) {
            grid.at(i - 1, j + 1) = new FireParticle();
        }
    }

    ignite_surroundings(curr_cell, grid);
}

bool FireParticle::is_affected_by(const int particle_id) const {
    return false;
}

void FireParticle::interact_with(const int particle_id, Cell cell, Grid& grid) const {
    switch(particle_id) {
        default: {

        }
    }
}

Color3 FireParticle::get_color() const {
    if(lifetime_left_ <= 5)
        return Color3(1.0f, 0.6f, 0.0f);
    return Color3(1.00f, 0.0f, 0.0f); 
}

void FireParticle::set_spawn_on_death(Particle* particle) {
    spawn_on_death_ = particle;
}

void FireParticle::ignite_surroundings(const Cell cell, Grid& grid) {
    delay_until_inflamed_--;

    if(delay_until_inflamed_ <= 0) {
        delay_until_inflamed_ = 5;

        if(cell.y < GRID_COLUMNS-1 && !grid.is_cell_empty(cell.up()) && grid.at(cell.up())->is_affected_by(PARTICLE_FIRE)) {
            grid.at(cell.up())->interact_with(PARTICLE_FIRE, cell.up(), grid);
        }
        else if(cell.y > 0 && !grid.is_cell_empty(cell.down()) && grid.at(cell.down())->is_affected_by(PARTICLE_FIRE)) {
            grid.at(cell.down())->interact_with(PARTICLE_FIRE, cell.down(), grid);
        }
        else if(cell.x > 0 && !grid.is_cell_empty(cell.left()) && grid.at(cell.left())->is_affected_by(PARTICLE_FIRE)) {
            grid.at(cell.left())->interact_with(PARTICLE_FIRE, cell.left(), grid);
        }
        else if(cell.x < GRID_ROWS-1 && !grid.is_cell_empty(cell.right()) && grid.at(cell.right())->is_affected_by(PARTICLE_FIRE)) {
            grid.at(cell.right())->interact_with(PARTICLE_FIRE, cell.right(), grid);
        }
        else if(cell.x > 0 && cell.y > 0 && !grid.is_cell_empty(cell.down_left()) && grid.at(cell.down_left())->is_affected_by(PARTICLE_FIRE)) {
            grid.at(cell.down_left())->interact_with(PARTICLE_FIRE, cell.down_left(), grid);
        }
        else if(cell.x < GRID_ROWS-1 && cell.y > 0 && !grid.is_cell_empty(cell.down_right()) && grid.at(cell.down_right())->is_affected_by(PARTICLE_FIRE)) {
            grid.at(cell.down_right())->interact_with(PARTICLE_FIRE, cell.down_right(), grid);
        }
        else if(cell.x < GRID_ROWS-1 && cell.y < GRID_COLUMNS-1 && !grid.is_cell_empty(cell.up_right()) && grid.at(cell.up_right())->is_affected_by(PARTICLE_FIRE)) {
            grid.at(cell.up_right())->interact_with(PARTICLE_FIRE, cell.up_right(), grid);
        }
        else if(cell.x > 0 && cell.y < GRID_COLUMNS-1 && !grid.is_cell_empty(cell.up_left()) && grid.at(cell.up_left())->is_affected_by(PARTICLE_FIRE)) {
            grid.at(cell.up_left())->interact_with(PARTICLE_FIRE, cell.up_left(), grid);
        }
    }
}


// Steam Particle
//==============================================================================
const std::string SteamParticle::name = "Steam";

void SteamParticle::update(const int i, const int j, Grid& grid) {
    Cell curr_cell(i, j);
    m_lifetime_left--;

    if(m_lifetime_left <= 0) {
        grid.remove(curr_cell.x, curr_cell.y);
        return;
    }

    Direction direction = gen_random_weighted_vertical_direction(60, 20, 20);

    if(j < GRID_COLUMNS-1 && grid.is_cell_empty(curr_cell.up()) && direction == Direction::UP) {
        grid.swap(curr_cell, curr_cell.up());
    }
    else if(i > 0 && j < GRID_COLUMNS-1 && grid.is_cell_empty(curr_cell.up_left()) && direction == Direction::UP_LEFT) {
        grid.swap(curr_cell, curr_cell.up_left());
    }
    else if(i < GRID_ROWS-1 && j < GRID_COLUMNS-1 && grid.is_cell_empty(curr_cell.up_right()) && direction == Direction::UP_RIGHT) {
        grid.swap(curr_cell, curr_cell.up_right());
    }
    else if(i > 0 && grid.is_cell_empty(curr_cell.left())) {
        grid.swap(curr_cell, curr_cell.left());
    }
    else if(i < GRID_ROWS-1 && grid.is_cell_empty(curr_cell.right())) {
        grid.swap(curr_cell, curr_cell.right());
    }
}

bool SteamParticle::is_affected_by(const int particle_id) const {
    return false;
}

void SteamParticle::interact_with(const int particle_id, Cell cell, Grid& grid) const {
    switch(particle_id) {
        default: {

        }
    }
}

Color3 SteamParticle::get_color() const {
    return Color3(0.75f, 0.75f, 0.75f); 
}


//==============================================================================
// State Management
//==============================================================================


int ParticleMgr::activeParticle = PARTICLE_SAND;
int ParticleMgr::particleSize = 0;

ParticleMgr::ParticleMgr(Window *const window)
{
    PARTICLE_MGR_WORKER_THREAD = std::thread(plot_particles_in_grid, window);
}

ParticleMgr::~ParticleMgr()
{
    PARTICLE_MGR_KEEP_THREAD_RUNNING = false;
    PARTICLE_MGR_WORKER_THREAD.join();
}

void plot_particles_in_grid(Window* window)
{
    static double xpos, ypos;

    while(PARTICLE_MGR_KEEP_THREAD_RUNNING) {
        if(PARTICLE_MGR_DO_WORK_IN_THREAD) {
            window->getCursorPos(&xpos, &ypos);
            int amount_to_plot;
            switch(ParticleMgr::particleSize) {
                case PARTICLE_SIZE_ZERO:
                    amount_to_plot = 1;  // 1x1
                    break;
                case PARTICLE_SIZE_ONE:
                    amount_to_plot = 4;  // 2x2
                    break;
                case PARTICLE_SIZE_TWO:
                    amount_to_plot = 16; // 4x4
                    break;
            }

            std::vector<Particle*> particles;
            //Particle* particles[amount_to_plot];
            switch(ParticleMgr::activeParticle) {
                int i;
                case(PARTICLE_WATER): {
                    for(i = 0; i < amount_to_plot; ++i)
                        particles.push_back(new WaterParticle());
                    break;
                }
                case(PARTICLE_SAND): {
                    for(i = 0; i < amount_to_plot; ++i)
                        particles.push_back(new SandParticle());
                    break;
                }
                case(PARTICLE_WALL): {
                    for(i = 0; i < amount_to_plot; ++i)
                        particles.push_back(new WallParticle());
                    break;
                }
                case(PARTICLE_SMOKE): {
                    for(i = 0; i < amount_to_plot; ++i)
                        particles.push_back(new SmokeParticle());
                    break;
                }
                case(PARTICLE_WOOD): {
                    for(i = 0; i < amount_to_plot; ++i)
                        particles.push_back(new WoodParticle());
                    break;
                }
                case(PARTICLE_FIRE): {
                    for(i = 0; i < amount_to_plot; ++i)
                        particles.push_back(new FireParticle());
                    break;
                }
                case(PARTICLE_STEAM): {
                    for(i = 0; i < amount_to_plot; ++i)
                        particles.push_back(new SteamParticle());
                    break;
                }
            }

            int width, height;
            window->getSize(&width, &height);

            // Sync cursor to where the particles render at. The particles
            // will render offset from the cursor position without this.
            double x_over_width = xpos / width, y_over_height = ypos / height;
            int conversion_x = x_over_width * GRID_ROWS;
            int conversion_y = y_over_height * GRID_COLUMNS;

            // Flip the cursor's y-position such that it increases upwards.
            // This is necessary because I like working with coordinate systems
            // that have the origin in the bottom-left as opposed to the top-left.
            plot(Cell(conversion_x, int(GRID_COLUMNS-conversion_y)), amount_to_plot, particles);

            for(int i = 0; i < amount_to_plot; ++i)
                particles[i] = nullptr;
        }
    }
}
