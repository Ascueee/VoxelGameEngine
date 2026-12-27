#include <iostream>
#include <thread>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <Entity.hpp>
#include <WorldGeneratorThread.hpp>
#include <BiomeStorage.hpp>
#include <TextureAtlasStorage.hpp>
#include <TextureStorage.hpp>
#include <VoxelStorage.hpp>
#include <BlockModelStorage.hpp>
#include <ModelStorage.hpp>
#include <RigStorage.hpp>
#include <DebugRenderer.hpp>
#include <StructureStorage.hpp>
#include <InputManager.hpp>
#include <ScriptStorage.hpp>
#include <sol/sol.hpp>
#include <GBuffer.hpp>
#include <ChunkRenderer.hpp>
#include <EntityRenderer.hpp>
#include <AnimationStorage.hpp>
#include <Animator.hpp>

//Packages
#include <Transform.hpp>
#include <CameraController.hpp>
#include <ModelController.hpp>
#include <EntityStorage.hpp>
#include <Script.hpp>

//ENGINE NOTES:
//THIS IS A VOXEL GAME ENGINE
//THERE ARE TWO MAIN PARTS TO THE ENGINE
//VOXEL WORLD GENERATOR: Chunks, Blocks, structures
//ENTITIES: Game objects thay interact with the world terrain(Player, NPC, Monster, Animal, etc)
static void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void GenerateWorld(){
    //std::cout << "[World Gen Thread] in world gen thread \n";

    WorldGeneratorThread::GenerateWorld();
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

#ifdef __APPLE__
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#else
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif

    GLFWwindow* window = glfwCreateWindow(1280, 720, "A Pirates Tale", nullptr, nullptr);

    if (!window)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, InputManager::MousePosition);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    // GLAD
    if (!gladLoadGLLoader(
        reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    unsigned int threads = std::thread::hardware_concurrency();
    std::cout << "[Main] Hardware threads {" << threads << "} \n";
    glEnable(GL_DEPTH_TEST);

    GBuffer deferredBuffer;

    //Loads all the systems initial data
    InputManager::Load(window);
    ChunkRenderer::Load();
    EntityRenderer::Load();
    DebugRenderer::Load();
    
    TextureAtlasStorage::Load();
    TextureStorage::Load();
    RigStorage::Load();
    AnimationStorage::Load();
    ModelStorage::Load();
    ScriptStorage::Load();
    EntityStorage::Load();

    VoxelStorage::Load();
    BiomeStorage::Load();
    BlockModelStorage::Load();
    StructureStorage::Load();

    EntityStorage::LoadEntities();

    WorldGeneratorThread::SetAnchorPos(EntityStorage::GetEntity("Player")->GetPackage<Transform>()->position);
    WorldGeneratorThread::Load();
    WorldGeneratorThread::StartGeneratorThread();

    ChunkRenderer::SetCamera(EntityStorage::GetEntity("Player")->GetPackage<CameraController>());
    EntityRenderer::SetCamera(EntityStorage::GetEntity("Player")->GetPackage<CameraController>());
    DebugRenderer::SetCamera(EntityStorage::GetEntity("Player")->GetPackage<CameraController>());
    deferredBuffer.Load();

    //worldGeneration.join();

    float lastFrameTime = (float)glfwGetTime();
    while (!glfwWindowShouldClose(window))
    {
        float currentTime = (float)glfwGetTime();
        float deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);


        glClearColor(0.2f, 0.4f, 0.8f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        int fbWidth, fbHeight;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);


        Animator::UpdateDeltaTime(deltaTime);
        EntityStorage::UpdateEntities();

        //Updates the world positions anchor to generate new chunks around it
        WorldGeneratorThread::SetAnchorPos(EntityStorage::GetEntity("Player")->GetPackage<Transform>()->position);

        //Deferred rendering pass through deferred buffer
        WorldGeneratorThread::LoadChunkMeshes();
        deferredBuffer.InitializeGBuffer();
        EntityStorage::GeometryPass();
        WorldGeneratorThread::GeometryPass();
        deferredBuffer.RenderQuadToScreen(EntityStorage::GetEntity("Player")->GetPackage<CameraController>(), fbWidth, fbHeight);
        deferredBuffer.UnBindBuffer(fbWidth, fbHeight);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    WorldGeneratorThread::JoinGeneratorThread();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

