/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <imgui/imgui.h>
#include <imgui/imgui_stdlib.h>

export module realworld:main.WorldRoom;
import realengine;
import :drawing.WorldDrawer;
import :items.Inventory;
import :items.InventoryUI;
import :items.ItemUser;
import :main.Room;
import :main.settings.GameSettings;
import :simulation.general.ActionCmdBuf;
import :simulation.general.ShaderMessageBroker;
import :simulation.objects.Player;
import :simulation.tiles.World;

export namespace rw {

/**
 * @brief Holds all gameplay-related objects.
 */
class WorldRoom: public Room {
public:
    static constexpr RoomName k_name = RoomName::World;
    using TransitionArgs             = std::string;

    explicit WorldRoom(const GameSettings& gameSettings);

    void sessionStart(const re::RoomTransitionArguments& args) override;
    void sessionEnd() override;
    void step() override;
    void render(const re::CommandBuffer& cb, f64 interpolationFactor) override;

    void windowResizedCallback(ivec2 oldSize, ivec2 newSize) override;
    void pipelineReloadedCallback(vk::Pipeline pipeline, i32 identifier) override;

private:
    using enum KeyBinding;

    void performWorldSimulationStep(const WorldDrawer::ViewEnvelope& viewEnvelope);

    void analyzeWorldForDrawing();

    vec2 newViewPos() const;

    void updateInventoryAndUI();

    void drawGUI(const re::CommandBuffer& cb);

    /**
     * @brief Loads a world. Previously loaded world is flushed without saving.
     *
     * @param worldName Filename of the world
     * @return True if successful, false otherwise. No change is done to current
     * world then.
     */
    bool loadWorld(const std::string& worldName);
    bool adoptWorld(const WorldSave& save);

    /**
     * @brief Saves the current world. Makes no changes to the world.
     *
     * @return True if successful, false otherwise.
     */
    bool saveWorld();
    void gatherWorld(WorldSave& save);

    glm::mat4 calculateWindowViewMat(vec2 windowDims) const;

    const GameSettings& m_gameSettings;
    ImFont* m_monospaceFont = ImGui::GetIO().Fonts->AddFontDefaultBitmap();

    re::StepDoubleBuffered<re::CommandBuffer> m_stepCmdBufs{
        re::CommandBuffer{{.debugName = "rw::WorldRoom::step[0]"}},
        re::CommandBuffer{{.debugName = "rw::WorldRoom::step[1]"}}
    };
    ActionCmdBuf m_acb;
    u64 m_stepN = 1;
    re::Semaphore m_simulationFinishedSem{re::SemaphoreCreateInfo{
        .type      = {vk::SemaphoreType::eTimeline, m_stepN},
        .debugName = "rw::WorldRoom::simulationFinished"
    }};
    re::SpriteBatch m_spriteBatch{re::SpriteBatchCreateInfo{
        .renderPassSubpass = mainRenderPass().subpass(0),
        .maxSprites        = 256,
        .maxTextures       = 32
    }};
    re::GeometryBatch m_geometryBatch{re::GeometryBatchCreateInfo{
        .topology          = vk::PrimitiveTopology::eLineList,
        .renderPassSubpass = mainRenderPass().subpass(0),
        .maxVertices       = 1024
    }};

    // View
    re::View2D m_worldView{engine().windowDims()};
    glm::mat4 m_windowViewMat = calculateWindowViewMat(engine().windowDims());

    // Gameplay
    Inventory m_playerInv;
    ItemUser m_itemUser;
    ShaderMessageBroker m_messageBroker;
    World m_world;
    WorldDrawer m_worldDrawer;
    Player m_player;
    InventoryUI m_invUI;
    f32 m_timeD = 0.0f; ///< Time in days

    // Developer-only states and functions
    void drawDeveloperGui();

    enum class DebugRelLightPos : i32 {
        Exact,
        CellCircling,
        CellOffset
    };
    struct DebugLight {
        vec3 color{1.0f};
        f32 intensity{1.5f};
        DebugRelLightPos relPos = DebugRelLightPos::Exact;
        vec2 offsetPx{};
    };
    void addDebugLightToWorld(vec2 basePosPx, const DebugLight& light);
    void drawDebugLightGui(const char* name, DebugLight& light);
    DebugLight m_playerLight{};
    DebugLight m_cursorLight{};
    bool m_stopDaytime = false;
    bool m_minimap     = false;
    bool m_shadows     = true;
    i32 m_newWorldSeed = 0;
    std::random_device m_rndDevice{};
};

} // namespace rw
