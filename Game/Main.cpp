#include "Engine.h"
#include "Framework/Scene.h"

//#define RTT
#define POST_PROCESS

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
		renderer.GetWindowWidth(),
		renderer.GetWindowHeight(),
		SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
		SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER,
		renderer
	);
	Resources().AddResource("render_texture", colorTexture);

	auto depthTexture = std::make_shared<Texture>();
	depthTexture->Create(
		renderer.GetWindowWidth(),
		renderer.GetWindowHeight(),
		SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
		SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
		renderer
	);

	Scene scene;
	scene.Load("Scenes/final_scene.json");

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
#ifdef  RTT
		if (renderer.BeginFrame())
		{
			// Render to texture
			scene.GetActorByName<Actor>("CameraA")->SetActive(false);
			scene.GetActorByName<Actor>("CameraB")->SetActive(true);
			scene.GetActorByName<Actor>("Quad")->SetActive(false);

			renderer.BeginRenderPass(*colorTexture, *depthTexture);
			scene.Draw(renderer);
			renderer.EndRenderPass();

			// Render to screen
			scene.GetActorByName<Actor>("CameraA")->SetActive(true);
			scene.GetActorByName<Actor>("CameraB")->SetActive(false);
			scene.GetActorByName<Actor>("Quad")->SetActive(true);

			renderer.BeginRenderPass();
			scene.Draw(renderer);
			renderer.EndRenderPass();

			Engine::Get().GetEditor().Draw(renderer);
			renderer.EndFrame();
		}	
#elif defined(POST_PROCESS)
		if (renderer.BeginFrame())
		{
			// Render to texture
			renderer.BeginRenderPass(*colorTexture, *depthTexture);
			scene.Draw(renderer);
			renderer.EndRenderPass();

			// Render to screen
			renderer.BeginRenderPass();
			scene.GetActorByName("PostProcess")->Draw(renderer);
			renderer.EndRenderPass();

			Engine::Get().GetEditor().Draw(renderer);
			renderer.EndFrame();
		}
#else
		if (renderer.BeginFrame())
		{
			renderer.BeginRenderPass();

			scene.Draw(renderer);
			renderer.EndRenderPass();
			Engine::Get().GetEditor().Draw(renderer);
			renderer.EndFrame();
		}
#endif

	}


	// SHUTDOWN
	Engine::Get().Quit();

	// Testing edits
	return 0;
}