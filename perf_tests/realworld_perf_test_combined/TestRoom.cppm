/**
 *  @file
 *  @author    Dubsky Tomas
 */
export module realworld.perf_tests.combined:TestRoom;
import realengine;
import realworld;

export namespace rw::perf_tests::combined {

/**
 * @brief Measures average FPS over 30 seconds of simulation
 */
class TestRoom: public rw::WorldRoom {
public:
    explicit TestRoom(const rw::GameSettings& gameSettings)
        : rw::WorldRoom{gameSettings} {}

    void sessionStart(const re::RoomTransitionArguments& args) override {
        engine().setWindowDims(ivec2{1920, 1080}, false);
        rw::WorldRoom::sessionStart(args);
    }

    void step() override {
        m_stepsSimulated++;
        if (m_stepsSimulated >= 30 * rw::k_physicsStepsPerSecond) {
            std::println(
                "Perf test finished - average FPS: {0}", m_framesRendered / 30.0
            );
            std::exit(0); // Hard exit to skip saving of chunks
        }
        rw::WorldRoom::step();
    }

    void render(const re::CommandBuffer& cb, f64 interpolationFactor) override {
        m_framesRendered++;
        rw::WorldRoom::render(cb, interpolationFactor);
    }

private:

    i32 m_stepsSimulated = 0;
    i32 m_framesRendered = 0;
};

} // namespace rw::perf_tests::combined
