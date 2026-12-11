#pragma once
#include "Resources/Resource.h"
#include "Core/Singleton.h"

#include <map>
#include <string>
#include <iostream>

namespace nu
{
	class ResourceManager : public Singleton<ResourceManager>
	{
	public:

		template <typename T, typename ... Args>
			requires std::derived_from<T, Resource>
		res_t<T> Get(const std::string& name, Args&& ... args);

		template<typename T, typename ... Args>
			requires std::derived_from<T, Resource>
		res_t<T> GetWithID(const std::string& id, const std::string& name, Args&& ... args);

		const auto& GetAll() const { return m_resources; }

		bool AddResource(const std::string& name, const res_t<Resource>& resource, bool overwrite = false)
		{
			auto iter = m_resources.find(name);
			if (iter != m_resources.end() && !overwrite)
			{
				std::cerr << "Resource already exists: " << name << "\n";
				return false;
			}
			m_resources[name] = resource;
			resource->SetName(name);
			return true;
		}

		void Clear() { m_resources.clear(); }

	private:
		std::map<std::string, res_t<Resource>> m_resources;
	};

	template<typename T, typename ...Args>
		requires std::derived_from<T, Resource>
	inline res_t<T> ResourceManager::Get(const std::string& name, Args && ...args)
	{
		auto iter = m_resources.find(name);
		if (iter != m_resources.end())
		{
			auto base = iter->second;
			auto resource = std::dynamic_pointer_cast<T>(base);

			if (resource == nullptr)
			{
				std::cerr << "Resource type mismatch: " << name << "\n";
				return res_t<T>();
			}
			std::cout << "Loaded resource: " << name << "\n";
			return resource;
		}

		res_t<T> resource = std::make_shared<T>();

		if (!resource->Load(name, std::forward<Args>(args) ...))
		{
			std::cerr << "Could not load resource: " << name << "\n";
			return res_t<T>();
		}

		resource->SetName(name);
		m_resources[name] = resource;
		std::cout << "Loaded resource: " << name << "\n";
		return resource;
	}

	template<typename T, typename ...Args>
		requires std::derived_from<T, Resource>
	inline res_t<T> ResourceManager::GetWithID(const std::string& id, const std::string& name, Args && ...args)
	{
		auto iter = m_resources.find(id);
		// check if exists
		if (iter != m_resources.end())
		{
			// get value in iterator
			auto base = iter->second;
			// cast to data type T
			auto resource = std::dynamic_pointer_cast<T>(base);
			// check if cast was successful
			if (resource == nullptr)
			{
				std::cerr << "Resource type mismatch: " << id << std::endl;
				return res_t<T>();
			}
			std::cout << "Loaded resource: " << name << "\n";

			// return resource
			return resource;
		}

		// load resource
		res_t<T> resource = std::make_shared<T>();
		if (resource->Load(name, std::forward<Args>(args)...) == false)
		{
			std::cerr << "Could not load resource: " << name << std::endl;
			return res_t<T>();
		}

		std::cout << "Loaded resource: " << name << "\n";
		// add resource to resource manager
		resource->SetName(id);
		m_resources[id] = resource;

		return resource;

	}

	inline ResourceManager& Resources() { return ResourceManager::Instance(); }
}