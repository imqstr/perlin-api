// Entity culling: leaves out actors and block entities that stand behind walls.
#include <perlin/perlin.hpp>

#include <unordered_map>
#include <vector>

using namespace perlin;

namespace {
    // Actors nearer than this are always drawn.
    constexpr float kNear = 4.0f;
    // Something has to stay out of sight for this many frames before it is left out. It comes back at once.
    constexpr int kFramesUntilHidden = 5;
    // A hidden list ends by itself after half a second, so nothing stays hidden if this mod stops.
    constexpr int kLeaseTicks = 10;
    constexpr uint32_t kMost = 1024;

    // One long number for the block at a position.
    int64_t keyOf(const abi::CullCell& cell) {
        return (int64_t(cell.x) & 0x3FFFFFF) << 38 | (int64_t(cell.z) & 0x3FFFFFF) << 12 | (cell.y & 0xFFF);
    }

    // Counts for how many frames in a row each thing was out of sight.
    template <class Key> class Unseen {
    public:
        // Returns true when it can be left out now.
        bool update(Key key, bool visible) {
            int& frames = next[key];
            frames = visible ? 0 : before[key] + 1;
            return frames >= kFramesUntilHidden;
        }
        void endFrame() {
            before.swap(next);
            next.clear();
        }

    private:
        std::unordered_map<Key, int> before, next;
    };
}

class EntityCulling : public Plugin {
    Unseen<uint64_t> unseenActors;
    Unseen<int64_t> unseenBlocks;

public:
    void onFrame(const abi::EventFrame&) {
        const auto actors = api::cull_actors_get(0, kMost);
        const auto blocks = api::cull_block_entities_get(0, kMost);
        if (!actors || !blocks)
            return; // no world

        // Ask about every box in one call. That is much faster than one call per box.
        std::vector<abi::CullBox> boxes;
        for (const auto& actor : actors->actors)
            boxes.push_back(actor.box);
        for (const auto& block : blocks->blockEntities)
            boxes.push_back(block.box);
        const auto test = api::cull_boxes_test(boxes, false, true, 0);
        if (!test)
            return;

        size_t index = 0;
        std::vector<uint64_t> hiddenActors;
        for (const auto& actor : actors->actors) {
            const bool visible = test->visible[index++] || actor.distance < kNear;
            if (unseenActors.update(actor.id, visible))
                hiddenActors.push_back(actor.id);
        }
        std::vector<abi::CullCell> hiddenBlocks;
        for (const auto& block : blocks->blockEntities)
            if (unseenBlocks.update(keyOf(block.cell), test->visible[index++]))
                hiddenBlocks.push_back(block.cell);
        unseenActors.endFrame();
        unseenBlocks.endFrame();

        // Name tags stay: the game shows them through walls.
        api::cull_actors_set(hiddenActors, true, kLeaseTicks);
        api::cull_block_entities_set(hiddenBlocks, kLeaseTicks);
    }
};
PERLIN_REGISTER(EntityCulling)
