// Neon Coast C++ / WebAssembly physics core.
// Vehicle collision resolution is performed here; browser input, AI,
// missions, HUD, and WebGL rendering remain in the JavaScript host.

using f32 = float;
using u32 = unsigned int;

namespace {
constexpr int MAX_CARS = 512;
constexpr int MAX_PAIRS = (MAX_CARS * (MAX_CARS - 1)) / 2;
constexpr f32 CITY_SIZE = 500.0f;
constexpr f32 CITY_WIDTH = 5000.0f;
constexpr f32 BEACH = 175.0f;

struct CarState {
    f32 x;
    f32 y;
    f32 radius;
    f32 velocity;
};

// Five floats per collision record: car index A, car index B,
// relative speed at impact, impact midpoint X, impact midpoint Y.
struct CollisionRecord {
    f32 a;
    f32 b;
    f32 relativeSpeed;
    f32 midpointX;
    f32 midpointY;
};

CarState carStates[MAX_CARS];
CollisionRecord collisionRecords[MAX_PAIRS];
unsigned char activeCars[MAX_CARS];
int collisionCount = 0;

u32 cityHash(int i, int j) {
    u32 h = static_cast<u32>(i) * 374761393u + static_cast<u32>(j) * 668265263u;
    h = (h ^ (h >> 13u)) * 1274126177u;
    return h ^ (h >> 16u);
}

bool blocked(f32 x, f32 y) {
    if (x > CITY_WIDTH * 0.5f - 14.0f && x < CITY_WIDTH * 0.5f + 14.0f &&
        y > CITY_WIDTH && y < CITY_WIDTH + 330.0f) return false;
    if (x < -BEACH || y < -BEACH || x > CITY_WIDTH + BEACH || y > CITY_WIDTH + BEACH) return true;
    if (x < 0.0f || y < 0.0f || x > CITY_WIDTH || y > CITY_WIDTH) return false;

    const int i = static_cast<int>(x / CITY_SIZE);
    const int j = static_cast<int>(y / CITY_SIZE);
    const f32 mx = x - static_cast<f32>(i) * CITY_SIZE;
    const f32 my = y - static_cast<f32>(j) * CITY_SIZE;
    const bool buildingCell = cityHash(i, j) % 10u >= 2u;
    return mx > 160.0f && my > 160.0f && mx < 480.0f && my < 480.0f && buildingCell;
}
}

extern "C" {

void set_car(int index, f32 x, f32 y, f32 radius, f32 velocity) {
    if (index < 0 || index >= MAX_CARS) return;
    carStates[index] = {x, y, radius, velocity};
}

// Preserves the original JavaScript order: active vehicles are selected
// once, then collisions are resolved sequentially so later pairs see the
// position and velocity changes caused by earlier pairs.
int compute_car_collisions(int count, f32 playerX, f32 playerY) {
    if (count < 0) count = 0;
    if (count > MAX_CARS) count = MAX_CARS;
    collisionCount = 0;

    constexpr f32 PLAYER_RADIUS_SQ = 1600.0f * 1600.0f;
    for (int i = 0; i < count; ++i) {
        const f32 dx = carStates[i].x - playerX;
        const f32 dy = carStates[i].y - playerY;
        activeCars[i] = (dx * dx + dy * dy < PLAYER_RADIUS_SQ) ? 1u : 0u;
    }

    for (int a = 0; a < count; ++a) {
        if (!activeCars[a]) continue;
        CarState &A = carStates[a];
        for (int b = a + 1; b < count; ++b) {
            if (!activeCars[b]) continue;
            CarState &B = carStates[b];
            const f32 dx = B.x - A.x;
            const f32 dy = B.y - A.y;
            const f32 distanceSquared = dx * dx + dy * dy;
            const f32 radiusSum = A.radius + B.radius;
            if (distanceSquared >= radiusSum * radiusSum || distanceSquared <= 0.0001f) continue;

            const f32 distance = __builtin_sqrtf(distanceSquared);
            if (distance <= 0.01f || distance >= radiusSum) continue;
            const f32 overlapHalf = (radiusSum - distance) * 0.5f;
            const f32 nx = dx / distance;
            const f32 ny = dy / distance;

            const f32 nextAx = A.x - nx * overlapHalf;
            const f32 nextAy = A.y - ny * overlapHalf;
            if (!blocked(nextAx, nextAy)) { A.x = nextAx; A.y = nextAy; }
            const f32 nextBx = B.x + nx * overlapHalf;
            const f32 nextBy = B.y + ny * overlapHalf;
            if (!blocked(nextBx, nextBy)) { B.x = nextBx; B.y = nextBy; }

            const f32 absA = A.velocity < 0.0f ? -A.velocity : A.velocity;
            const f32 absB = B.velocity < 0.0f ? -B.velocity : B.velocity;
            const f32 relativeSpeed = absA + absB;
            if (collisionCount < MAX_PAIRS) {
                CollisionRecord &out = collisionRecords[collisionCount++];
                out.a = static_cast<f32>(a);
                out.b = static_cast<f32>(b);
                out.relativeSpeed = relativeSpeed;
                out.midpointX = (A.x + B.x) * 0.5f;
                out.midpointY = (A.y + B.y) * 0.5f;
            }
            A.velocity *= 0.6f;
            B.velocity *= 0.6f;
        }
    }
    return collisionCount;
}

int get_collision_count() { return collisionCount; }
unsigned int get_collision_ptr() {
    return static_cast<unsigned int>(reinterpret_cast<unsigned long>(collisionRecords));
}
unsigned int get_car_ptr() {
    return static_cast<unsigned int>(reinterpret_cast<unsigned long>(carStates));
}
int get_max_cars() { return MAX_CARS; }
}
