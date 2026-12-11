#include "pch.h"
#include "CameraComponent.h"
#include "Core/Factory.h"
#include "Framework/Actor.h"
#include "Engine.h"

namespace nu
{
	FACTORY_REGISTER(CameraComponent);

	void CameraComponent::Start()
	{
		if (m_aspectRatio == -1.0f)
		{
			m_aspectRatio = Engine::Get().GetRenderer().GetWindowWidth() / Engine::Get().GetRenderer().GetWindowHeight();
		}
	}

	void CameraComponent::Update(float dt)
	{
		glm::vec3 forward = m_owner->GetTransform().Forward();

		m_view = glm::lookAtRH(m_owner->GetTransform().position, m_owner->GetTransform().position + forward, glm::vec3{ 0.0f, 1.0f, 0.0f });
		m_projection = (m_projectionType == ProjectionType::Perspective) ?
			glm::perspectiveRH_ZO(glm::radians(m_fov), m_aspectRatio, m_nearPlane, m_farPlane)
			: glm::orthoRH_ZO(-(m_size * 0.5f), (m_size * 0.5f), -(m_size * 0.5f * m_aspectRatio), (m_size * 0.5f * m_aspectRatio), m_nearPlane, m_farPlane);
	}

	void CameraComponent::Draw(const Renderer& r) const
	{
	}

	void CameraComponent::Read(const json::value_t& value)
	{
		RendererComponent::Read(value);

		JSON_READ_NAME(value, "fov", m_fov);
		JSON_READ_NAME(value, "near_plane", m_nearPlane);
		JSON_READ_NAME(value, "far_plane", m_farPlane);
		JSON_READ_NAME(value, "aspect_ratio", m_aspectRatio);
	}

	void CameraComponent::UpdateGui()
	{
		ImGui::Combo("Projection", (int*)&m_projectionType, "Perspective\0Orthographic\0");

		if (m_projectionType == ProjectionType::Perspective)
		{
			ImGui::DragFloat("FOV", &m_fov, 1.0f);
		}
		else
		{
			ImGui::DragFloat("Size", &m_size, 0.1f);
		}

		ImGui::DragFloat("Near Plane", &m_nearPlane, 1.0f);
		ImGui::DragFloat("Far Plane", &m_farPlane, 1.0f);
		ImGui::DragFloat("Aspect Ratio", &m_aspectRatio, 0.1f, 0.0f, 4.0f);
	}
}