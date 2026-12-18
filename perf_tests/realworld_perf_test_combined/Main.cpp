/**
 *  @file
 *  @author    Dubsky Tomas
 */
module realworld.perf_tests.combined:Main_impl;
import realengine;
import :TestRoom;

extern "C++" int main(int argc, char* argv[]) {
    vk::StructureChain chain{
        vk::PhysicalDeviceFeatures2{vk::PhysicalDeviceFeatures{}
                                        .setTessellationShader(true)
                                        .setVertexPipelineStoresAndAtomics(true)
                                        .setFragmentStoresAndAtomics(true)
                                        .setGeometryShader(true)
                                        .setMultiDrawIndirect(true)},
        vk::PhysicalDeviceVulkan12Features{}
            .setShaderInt8(true)
            .setUniformAndStorageBuffer8BitAccess(true)
            .setStorageBuffer8BitAccess(true)
            .setUniformBufferStandardLayout(true)
            .setShaderSampledImageArrayNonUniformIndexing(true)
            .setDescriptorBindingUpdateUnusedWhilePending(true)
            .setDescriptorBindingPartiallyBound(true)
            .setTimelineSemaphore(true),
        vk::PhysicalDeviceVulkan13Features{}.setSynchronization2(true)
    };

    re::MainProgram::initialize(
        re::MainProgramInitInfo{
            re::VulkanInitInfo{.deviceCreateInfoChain = &chain.get<>()}
        }
    );

    rw::WorldSaveLoader::deleteWorld("test");
    rw::WorldSaveLoader::saveWorld(rw::WorldSaveLoader::createWorld("test", 101), true);

    rw::GameSettings gameSettings{};

    auto* room =
        re::MainProgram::addRoom<rw::perf_tests::combined::TestRoom>(gameSettings);

    return re::MainProgram::run(room->name(), {std::string{"test"}});
}
