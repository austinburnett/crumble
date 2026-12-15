#pragma once

#include <string>
#include <thread>

#include <glm/vec3.hpp>

#include "grid.hpp"
#include "window.hpp"

using Color3 = glm::vec3;

inline bool        PARTICLE_MGR_KEEP_THREAD_RUNNING = true;
inline bool        PARTICLE_MGR_DO_WORK_IN_THREAD   = false;
inline std::thread PARTICLE_MGR_WORKER_THREAD;

typedef enum
{
    PARTICLE_SAND  = 0,
    PARTICLE_WATER = 1,
    PARTICLE_WALL  = 2,
    PARTICLE_SMOKE = 3,
    PARTICLE_WOOD  = 4,
    PARTICLE_FIRE  = 5,
    PARTICLE_STEAM = 6,
    NUM_PARTICLE_TYPES
} particle_t;

typedef enum
{
    PARTICLE_SIZE_ZERO  = 0,
    PARTICLE_SIZE_ONE   = 1,
    PARTICLE_SIZE_TWO   = 2,
    NUM_PARTICLE_SIZES
} particleSize_t;


class ParticleMgr
{
public:
    ParticleMgr(Window *const window);
    ~ParticleMgr();

    static int activeParticle;
    static int particleSize;
};

// This plots particles in the grid corresponding to the cursor's location
// which are in screen coordinates [0, 0], is in the top-left whereas the
// position [0, 0] in the grid corresponds to the bottom-left corner.
void plot_particles_in_grid(Window* window);

class Particle
{
public:
    Particle() = default;
    virtual ~Particle() = default;

    // Determines the behavior of the particle in the simulation.
    virtual void update(const int i, const int j, Grid& grid) = 0; 

    // Returns the color in RGB format.
    virtual Color3 get_color() const = 0;

    bool has_been_drawn  = false;

    // Used to lookup what this particle is affected by.
    // Is there a reaction between these two particles.
    virtual bool is_affected_by(const int particle_id) const = 0;

    // Determines how the particle interacts with the one specified.
    // How this particle with react to the particle specified.
    virtual void interact_with(const int particle_id, Cell cell, Grid& grid) const = 0;
};

// Liquids can fall down and move horizontally.
class Liquid
{
protected:
    // Return the rate at which it spreads out horizontally.
    virtual int get_dispersion_rate() const = 0;
};

// Gasses have a limited lifetime and can move in all direction.
class Gas
{
public:
    Gas()          = default;
    virtual ~Gas() = default;

protected:
    int m_lifetime_left = 2000; // Number of frames before it dissipates.
};

class SandParticle: public Particle
{
public:
    SandParticle() = default;

    void update(const int i, const int j, Grid& grid) override; 
    Color3 get_color() const override;
    bool is_affected_by(const int particle_id) const override;
    void interact_with(const int particle_id, Cell cell, Grid& grid) const override;

public:
    const static std::string name;
};

class WaterParticle: public Particle, public Liquid
{
public:
    WaterParticle() = default;

    void update(const int i, const int j, Grid& grid) override; 
    Color3 get_color() const override;
    bool is_affected_by(const int particle_id) const override;
    void interact_with(const int particle_id, Cell cell, Grid& grid) const override;

    int get_dispersion_rate() const override;

public:
    const static std::string name;
};

class WallParticle: public Particle
{
public:
    WallParticle() = default;

    void update(const int i, const int j, Grid& grid) override; 
    Color3 get_color() const override;
    bool is_affected_by(const int particle_id) const override;
    void interact_with(const int particle_id, Cell cell, Grid& grid) const override;

public:
    const static std::string name;
};

class SmokeParticle: public Particle, Gas
{
public:
    SmokeParticle() = default;

    void update(const int i, const int j, Grid& grid) override; 
    Color3 get_color() const override;
    bool is_affected_by(const int particle_id) const override;
    void interact_with(const int particle_id, Cell cell, Grid& grid) const override;

public:
    const static std::string name;
};

class WoodParticle: public Particle
{
public:
    WoodParticle() = default;

    void update(const int i, const int j, Grid& grid) override; 
    Color3 get_color() const override;
    bool is_affected_by(const int particle_id) const override;
    void interact_with(const int particle_id, Cell cell, Grid& grid) const override;

    Particle* by_fire() const;

    const static std::string name;
};

class FireParticle: public Particle
{
public:
    FireParticle() = default;

    void update(const int i, const int j, Grid& grid) override; 
    Color3 get_color() const override;
    bool is_affected_by(const int particle_id) const override;
    void interact_with(const int particle_id, Cell cell, Grid& grid) const override;

    const static std::string name;

private:
    void set_spawn_on_death(Particle* particle);
    void ignite_surroundings(const Cell cell, Grid& grid);

    Particle* spawn_on_death_ = NULL;
    int delay_until_inflamed_   = 5;       // Slows the spread of fire.
    int lifetime_left_          = 10;      // The duration of the fire.
};

class SteamParticle: public Particle, Gas
{
public:
    SteamParticle() = default;

    void update(const int i, const int j, Grid& grid) override; 
    Color3 get_color() const override;
    bool is_affected_by(const int particle_id) const override;
    void interact_with(const int particle_id, Cell cell, Grid& grid) const override;

    const static std::string name;

private:
    // Modify from top to bottom.
    int up_chance       = 40;
    int up_left_chance  = 30;
    int up_right_chance = 30;
};

