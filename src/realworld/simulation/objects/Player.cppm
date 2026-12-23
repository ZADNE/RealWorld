/**
 *  @file
 *  @author    Dubsky Tomas
 */
module;
#include <realworld/simulation/objects/shaders/PlayerHitboxSB.glsl.gen.hpp>
#include <realworld/simulation/objects/shaders/PlayerMovementPC.glsl.gen.hpp>

export module realworld:simulation.objects.Player;
import realengine;
import realworld.constants;
import :save.WorldSave;
import :simulation.general.ActionCmdBuf;
import :simulation.objects.Hitbox;
import :simulation.objects.shaders.AllShaders_gen;
import :resources.ResourceIndex;

export namespace rw {

/**
 * @brief Dimensions of player's hitbox
 */
constexpr glm::vec2 k_playerDimsPx{28.0f, 48.0f}; // NOLINT(*-magic-numbers)

/**
 * @brief Simulates and draws the user-controlled character
 */
class Player {
public:
    Player()
        : Player{glsl::PlayerHitboxSB{
              .dimsPx = glm::ivec2(k_playerDimsPx) - 1,
          }} {}

    void adoptSave(
        const PlayerSave& save, const re::Texture& worldTexture, glm::ivec2 worldTexCh
    );
    void gatherSave(PlayerSave& save) const;

    glm::vec2 centerPx() const;

    Hitbox hitbox() const { return Hitbox{botLeftPx(), k_playerDimsPx}; }

    /**
     * @brief Moves the player based on its surroundings tiles and user input
     * @param acb Command buffer that will be used to record the commands
     * @param dir Walking direction: -1 = go left, 0 = stay still, +1 = go right
     * @param jump The player jumps if this is true and if the player stands on
     * solid ground
     * @param autojump Tells whether the player should automatically jump
     * over obstacles
     */
    void step(const ActionCmdBuf& acb, float dir, bool jump, bool autojump);

    void draw(re::SpriteBatch& spriteBatch);

private:

    glsl::PlayerMovementPC m_pc{
        .acceleration    = 0.5f,
        .maxWalkVelocity = 6.0f, // NOLINT(*-magic-numbers)
        .jumpVelocity    = 7.0f, // NOLINT(*-magic-numbers)
        .writeIndex      = 1
    };

    Player(const glsl::PlayerHitboxSB& initSB);

    // clang-format off: Do not cut "player" literal in half...
    re::TextureShaped m_playerTex = re::RM::textureUnmanaged(textureID<"player">());
    // clang-format on

    re::Buffer m_hitboxBuf;
    re::BufferMapped<glsl::PlayerHitboxSB> m_hitboxStageBuf;
    glm::vec2 m_oldBotLeftPx{};

    re::PipelineLayout m_pipelineLayout{{}, {.comp = glsl::movePlayer_comp}};
    re::Pipeline m_movePlayerPl{
        {.pipelineLayout = *m_pipelineLayout, .debugName = "rw::Player::movePlayer"},
        {.comp = glsl::movePlayer_comp}
    };
    re::DescriptorSet m_descriptorSet{re::DescriptorSetCreateInfo{
        .layout    = m_pipelineLayout.descriptorSetLayout(0),
        .debugName = "rw::Player::descriptorSet"
    }};

    glm::vec2 botLeftPx() const;
};

} // namespace rw
