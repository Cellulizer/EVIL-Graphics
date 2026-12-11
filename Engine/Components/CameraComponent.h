#pragma once
#include "RendererComponent.h"

namespace nu
{
	class CameraComponent : public RendererComponent
	{
	public:
		enum class ProjectionType
		{
			Perspective,
			Orthographic
		};
	public:
		CLASS_PROTOTYPE(CameraComponent);

		void Start() override;
		void Update(float dt) override;

		void Draw(const Renderer& renderer) const override;

		void Read(const json::value_t& value) override;

		void UpdateGui() override;

		void SetFOV(float fov) { m_fov = fov; }
		void GetFOV(float fov) { m_fov = fov; }
		void SetNearPlane(float nearPlane) { m_nearPlane = nearPlane; }
		void GetNearPlane(float nearPlane) { m_nearPlane = nearPlane; }
		void SetFarPlane(float farPlane) { m_farPlane = farPlane; }
		void GetFarPlane(float farPlane) { m_farPlane = farPlane; }
		const glm::mat4x4& GetView() const { return m_view; }
		const glm::mat4x4& GetProjection() const { return m_projection; }

	private:
		glm::mat4x4 m_view;
		glm::mat4x4 m_projection;

		float m_fov = 70.0f;
		float m_nearPlane = 0.001f;
		float m_farPlane = 250.0f;
		float m_aspectRatio = -1.0f;

		float m_size = 5.0f;

		ProjectionType m_projectionType = ProjectionType::Perspective;
	};
}
