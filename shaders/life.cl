#define GRID_SIZE 32
#define CELL_COUNT (GRID_SIZE * GRID_SIZE * GRID_SIZE)

uint random(uint seed) {
    uint n = seed * 747796405u + 2891336453u;
    n = ((n >> ((n >> 28) + 4)) ^ n) * 277803737u;
    n = (n >> 22) ^ n;
    return n;
}

__kernel void initializeCells(__global uchar* states) {
    int id = get_global_id(0);

    if (id >= CELL_COUNT)
        return;

    // Deterministic pseudo-random initial population.
    uint n = random((uint)id);
    states[id] = (n % 100 < 20) ? 1 : 0;
}

__kernel void updateCells(__global const uchar* currentState, __global uchar* nextState) {
    int id = get_global_id(0);

    if (id >= CELL_COUNT)
        return;

    int x = id % GRID_SIZE;
    int y = (id / GRID_SIZE) % GRID_SIZE;
    int z = id / (GRID_SIZE * GRID_SIZE);

    int aliveNeighbors = 0;

    for (int dz = -1; dz <= 1; ++dz) {
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {

                if (dx == 0 && dy == 0 && dz == 0)
                    continue;

                int nx = x + dx;
                int ny = y + dy;
                int nz = z + dz;

                if (nx < 0 || nx >= GRID_SIZE ||
                    ny < 0 || ny >= GRID_SIZE ||
                    nz < 0 || nz >= GRID_SIZE)
                    continue;

                int neighborId = nx + ny * GRID_SIZE + nz * GRID_SIZE * GRID_SIZE;
                aliveNeighbors += currentState[neighborId];
            }
        }
    }

    uchar alive = currentState[id];

    nextState[id] = alive
        ? (aliveNeighbors == 5 || aliveNeighbors == 6)
        : (aliveNeighbors == 4);
}

__kernel void writePositions(__global const uchar* states, __global float4* positions) {
    int id = get_global_id(0);

    if (id >= CELL_COUNT)
        return;

    int x = id % GRID_SIZE;
    int y = (id / GRID_SIZE) % GRID_SIZE;
    int z = id / (GRID_SIZE * GRID_SIZE);

    float spacing = 1.0f;

    positions[id] = (float4)(
        (x - (GRID_SIZE - 1) * 0.5f) * spacing,
        (y - (GRID_SIZE - 1) * 0.5f) * spacing,
        (z - (GRID_SIZE - 1) * 0.5f) * spacing,
        (float)states[id]
    );
}