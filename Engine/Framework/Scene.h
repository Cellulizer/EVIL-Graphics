#pragma once
#include "Framework/Actor.h"
#include "Editor/Editor.h"

#include <vector>
#include <string>
#include <memory>

namespace nu
{
	class Scene : public IGUI
	{
	public:
		Scene() = default;
		void AddActor(std::unique_ptr<Actor> actor);

		bool Load(const std::string& sceneName);

		void Update(float dt);
		void UpdateGui() override;
		void Draw(const class Renderer& renderer);

		template<typename T = Actor>
		T* GetActorByName(const std::string& name);

		template<typename T = Actor>
		std::vector<T*> GetActorsByTag(const std::string& tag);

		int GetActorCountByTag(const std::string& tag) const;

		template<typename T>
		std::vector<T*> GetActorsByType(const std::string& type);

		const auto& GetActors() const { return m_actors; }

		void RemoveAllActors(bool include_persistent = false);

		void ClearActors() { m_pending_clear = true; }
	

	private:
		bool m_pending_clear = false;
		std::vector<std::unique_ptr<Actor>> m_actors;
		std::vector<std::unique_ptr<Actor>> m_pending_actors;

		glm::vec3 m_ambient = glm::vec3{ 0.33f };
	};

	template<typename T>
	inline T* Scene::GetActorByName(const std::string& name)
	{
		for (auto& actor : m_actors)
		{
			T* actorT = dynamic_cast<T*>(actor.get());
			if (actorT && actorT->m_name == name)
			{
				return actorT;
			}
		}
		
		return nullptr;
	}

	template<typename T>
	inline std::vector<T*> Scene::GetActorsByTag(const std::string& tag)
	{
		std::vector<T*> result;

		for (auto& actor : m_actors)
		{
			T* actorT = dynamic_cast<T*>(actor.get());
			if (actorT && actorT->m_tag == tag)
			{
				result.push_back(actorT);
			}
		}

		return result;
	}

	template<typename T>
	inline std::vector<T*> Scene::GetActorsByType(const std::string& type)
	{
		std::vector<T*> foundActors;
		for (auto& actor : m_actors)
		{
			T* actorT = dynamic_cast<T*>(actor.get());
			if (actorT && actorT->m_type == type)
			{
				foundActors.push_back(actorT);
			}
		}

		return foundActors;
	}
}