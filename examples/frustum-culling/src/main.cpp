// Frustum culling: works out by itself what the camera can see, and leaves out the rest.
#include <perlin/perlin.hpp>

#include <cmath>
#include <vector>

using namespace perlin;

namespace {
    // The view is the one of the last frame and the camera may have turned since then. So everything is
    // kept that is only a little outside: this many blocks, and more the farther it is away.
    constexpr double kMargin = 4.0;
    constexpr double kMarginPerBlock = 0.25;
    // Sections nearer than this are always kept. Terrain outside the picture may still throw a shadow into it.
    constexpr double kNear = 32.0;
    // A hidden list ends by itself after half a second, so nothing stays hidden if this mod stops.
    constexpr int kLeaseTicks = 10;
    constexpr int kMostSections = 16384;

    double distanceTo(const abi::CullView& view, const abi::CullBox& box) {
        const auto outside = [](double at, double low, double high) {
            return at < low ? low - at : at > high ? at - high : 0.0;
        };
        const double x = outside(view.x, box.minX, box.maxX);
        const double y = outside(view.y, box.minY, box.maxY);
        const double z = outside(view.z, box.minZ, box.maxZ);
        return std::sqrt(x * x + y * y + z * z);
    }

    // The view has six planes a, b, c, d. A point is on the inner side of one when ax + by + cz + d >= 0.
    // A box is out of view when even its corner farthest along a plane is on the outer side of it.
    bool canSee(const abi::CullView& view, const abi::CullBox& box) {
        const double distance = distanceTo(view, box);
        const double margin = kMargin + kMarginPerBlock * distance;
        for (int plane = 0; plane < 6; plane++) {
            const float* p = &view.planes[plane * 4];
            // The planes count from the camera.
            const double x = (p[0] >= 0 ? box.maxX : box.minX) - view.x;
            const double y = (p[1] >= 0 ? box.maxY : box.minY) - view.y;
            const double z = (p[2] >= 0 ? box.maxZ : box.minZ) - view.z;
            if (p[0] * x + p[1] * y + p[2] * z + p[3] < -margin)
                return false;
        }
        return true;
    }

    // A section is a cube of 16 blocks.
    abi::CullBox boxOf(const abi::CullCell& cell) {
        return {cell.x * 16.0,        cell.y * 16.0,        cell.z * 16.0,
                cell.x * 16.0 + 16.0, cell.y * 16.0 + 16.0, cell.z * 16.0 + 16.0};
    }
}

class FrustumCulling : public Plugin {
public:
    void onFrame(const abi::EventFrame&) {
        const auto view = api::cull_view_get();
        if (!view)
            return; // no world

        if (const auto actors = api::cull_actors_get(0, 4096)) {
            std::vector<uint64_t> hidden;
            for (const auto& actor : actors->actors)
                if (!canSee(*view, actor.box))
                    hidden.push_back(actor.id);
            api::cull_actors_set(hidden, true, kLeaseTicks);
        }

        const int radius = view->renderDistance < 64 ? view->renderDistance : 64;
        if (const auto sections = api::cull_sections_get(radius, kMostSections)) {
            std::vector<abi::CullCell> hidden;
            for (const auto& section : sections->sections)
                if (const auto box = boxOf(section.cell); distanceTo(*view, box) >= kNear && !canSee(*view, box))
                    hidden.push_back(section.cell);
            api::cull_sections_set(hidden, kLeaseTicks);
        }
    }
};
PERLIN_REGISTER(FrustumCulling)
