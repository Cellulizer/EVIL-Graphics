#include "Engine.h"
#include "Framework/Scene.h"


using namespace nu;

int main()
{
	// don't move this
	SetWorkingDirectory("Assets");
	// don't move this


	// INITIALIZATION
	Engine::Get().Initialize();
	auto& renderer = Engine::Get().GetRenderer();

	auto colorTexture = std::make_shared<Texture>();
	colorTexture->Create(
		512,
		512,
		SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
		SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
		renderer
	);
	auto depthTexture = std::make_shared<Texture>();
	depthTexture->Create(
		512,
		512,
		SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
		SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
		renderer
	);

	Scene scene;
	scene.Load("Scenes/test_scene-skybox.json");

	// MAIN LOOP
	bool quit = false;

	while (!quit) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			// UPDATE
			Engine::Get().GetEditor().ProcessEvent(event);
			if (event.type == SDL_EVENT_QUIT) {
				quit = true;
			}
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_ESCAPE) {
				quit = true;
			}
		}

		// ENGINE
		Engine::Get().Update();
		float dt = Engine::Get().GetTime().GetDeltaTime();
		// SCENE
		scene.Update(dt);

		// EDITOR
		Engine::Get().GetEditor().BeginFrame();
		Engine::Get().GetEditor().Update(scene);


		// RENDER
		renderer.BeginFrame();

		scene.Draw(renderer);
		renderer.EndRenderPass();
		Engine::Get().GetEditor().Draw(renderer);
		renderer.EndFrame();

	}


	// SHUTDOWN
	Engine::Get().Quit();

	// Testing edits
	return 0;
}