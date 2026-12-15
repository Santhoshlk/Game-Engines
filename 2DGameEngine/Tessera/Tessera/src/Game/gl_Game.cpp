#include "gl_Game.h"
#include <GL/glew.h>
#include  <GL/GL.h>
#include <iostream>
#include "Renderer.h"
#include <gtc/matrix_transform.hpp>
#include "ShaderProgram.h"
#include "ECS.h"
#include "MovementSystem.h"


gl_Game::gl_Game(bool vsync, int w, int h, int fps) :bVsync(vsync)
{
    width = w;
    height = h;
    renderer = std::make_unique<Renderer>();
    nanosecperframe = pow(10.f,9) / static_cast<float>(fps);
}
void gl_Game::Initialize()
{
    // Init SDL
    if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO))
    {
        printf("The SDL has not been Initialized Properly");
        SDL_Quit();
        return;
    }

    // Set The window Properties and Create the window

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG | SDL_GL_CONTEXT_DEBUG_FLAG);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE);


    SDL_Window* mainWindow = SDL_CreateWindow("Main Window",width,height,SDL_WINDOW_BORDERLESS | SDL_WINDOW_OPENGL);

    if (!mainWindow)
    {
        printf("The Window Creation has Failed");
        SDL_Quit();
        return;
    }

    GameWindow = mainWindow;
    // keep it true Fullscreen
    const SDL_DisplayMode* DisplayMode = SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay());

    SDL_SetWindowFullscreenMode(GameWindow, DisplayMode);
    SDL_SetWindowFullscreen(GameWindow, true);


    //Create a context
    SDL_GLContext CurrentContext = SDL_GL_CreateContext(GameWindow);

    if (!CurrentContext)
    {
        printf("The Context  Creation Failed");
        SDL_GL_DestroyContext(CurrentContext);
        SDL_DestroyWindow(GameWindow);
        GameWindow = nullptr;
        SDL_Quit();
        return;
    }

    // now add vsync

    SDL_GL_SetSwapInterval(bVsync);

    // Get the FrameBuffer size for viewport

    int FrameBufferWidth, FrameBufferHeight;

    SDL_GetWindowSizeInPixels(GameWindow,&FrameBufferWidth,&FrameBufferHeight);

    glewExperimental = GL_TRUE;

    if (glewInit()!=GLEW_OK)
    {
        printf("The Glew Initialization Failed");
        SDL_GL_DestroyContext(CurrentContext);
        SDL_DestroyWindow(GameWindow);
        GameWindow = nullptr;
        SDL_Quit();
        return;
    }

    glViewport(0, 0, FrameBufferWidth, FrameBufferHeight);



}

void gl_Game::Setup()
{
    //TODO :
    // define entity
    // tank = registry.CreateEntity();
    // tank.AddComponent<TransformComponent>();
    // tank.AddComponent<SpriteComponent>();
    // tank.AddComponent<BoxComponent>();

}

void gl_Game::Run()
{
    Game::Run();
}

void gl_Game::Destroy()
{
    SDL_DestroyWindow(GameWindow);
    GameWindow = nullptr;
    SDL_Quit();
    
}

gl_Game::~gl_Game()
{
    Destroy();
    std::cout << "The gl game instance has been destroyed ." << std::endl;
}

void gl_Game::ProcessInput()
{
    // yep call super for all
    Game::ProcessInput();
  
    

}

void gl_Game::Update()
{
  
    Game::Update();

    //TODO :
    // MovementSystem.update(deltatime);
}

void gl_Game::Render()
{
    
    renderer->Clear();

    // do the rendering


    SDL_GL_SwapWindow(GameWindow);
}
