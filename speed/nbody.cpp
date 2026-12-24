#include <cmath>
#include <print>
#include <vector>

struct Body {
    double x, y, z, vx, vy, vz, mass;
};

constexpr double SOLAR = 39.47841760435743, DAYS = 365.24;

static Body body(double x, double y, double z, double vx, double vy, double vz, double mass) {
    return {x, y, z, vx * DAYS, vy * DAYS, vz * DAYS, mass * SOLAR};
}

static double energy(const std::vector<Body> &bodies) {
    double e = 0;
    for (size_t i = 0; i < bodies.size(); i++) {
        const Body &b = bodies[i];
        e += 0.5 * b.mass * (b.vx * b.vx + b.vy * b.vy + b.vz * b.vz);
        for (size_t j = i + 1; j < bodies.size(); j++) {
            const Body &c = bodies[j];
            double dx = b.x - c.x, dy = b.y - c.y, dz = b.z - c.z;
            e -= b.mass * c.mass / std::sqrt(dx * dx + dy * dy + dz * dz);
        }
    }
    return e;
}

int main() {
    std::vector<Body> bodies{
        body(0, 0, 0, 0, 0, 0, 1),
        body(4.84143144246472090, -1.16032004402742839, -0.103622044471123109, 0.00166007664274403694, 0.00769901118419740425, -0.0000690460016972063023, 0.000954791938424326609),
        body(8.34336671824457987, 4.12479856412430479, -0.403523417114321381, -0.00276742510726411133, 0.00499852801234917238, 0.0000230417297573763929, 0.000285885980666130812),
        body(12.8943695621391310, -15.1111514016986312, -0.223307578892655734, 0.00296460137564761618, 0.00237847173959480950, -0.0000296589568540237556, 0.0000436624404335156298),
        body(15.3796971148509165, -25.9193146099879641, 0.179258772950371181, 0.00268067772490389322, 0.00162824170038242295, -0.0000951592254519715870, 0.0000515138902046611451),
    };
    double px = 0, py = 0, pz = 0, dt = 0.01;
    for (const Body &b : bodies) {
        px += b.vx * b.mass;
        py += b.vy * b.mass;
        pz += b.vz * b.mass;
    }
    bodies[0].vx = -px / SOLAR;
    bodies[0].vy = -py / SOLAR;
    bodies[0].vz = -pz / SOLAR;
    std::println("{:.9f}", energy(bodies));
    for (int step = 0; step < 2000000; step++) {
        for (size_t i = 0; i < bodies.size(); i++) {
            Body &b = bodies[i];
            for (size_t j = i + 1; j < bodies.size(); j++) {
                Body &c = bodies[j];
                double dx = b.x - c.x, dy = b.y - c.y, dz = b.z - c.z;
                double d2 = dx * dx + dy * dy + dz * dz;
                double mag = dt / (d2 * std::sqrt(d2));
                b.vx -= dx * c.mass * mag;
                b.vy -= dy * c.mass * mag;
                b.vz -= dz * c.mass * mag;
                c.vx += dx * b.mass * mag;
                c.vy += dy * b.mass * mag;
                c.vz += dz * b.mass * mag;
            }
        }
        for (Body &b : bodies) {
            b.x += dt * b.vx;
            b.y += dt * b.vy;
            b.z += dt * b.vz;
        }
    }
    std::println("{:.9f}", energy(bodies));
}
