#include "Camera.h"

Camera::Camera(int width, int height)
{
	constexpr float pitch_radians = DirectX::XMConvertToRadians(30.0f);
	this->Rotate(pitch_radians, 0.0f);
	this->UpdateAspectRatio(width, height);
}

void Camera::Zoom(float amount)
{
	m_Distance = std::clamp(m_Distance + amount, 2.0f, 30.0f);
	CalculateView();
}

void Camera::UpdateAspectRatio(int width, int height)
{
	if (height > 0)
	{
		m_AspectRatio = static_cast<float>(width) / static_cast<float>(height);
		CalculateProjection();
	}
}

void Camera::UpdateFov(float fov)
{
	m_FieldOfViewDegrees = std::clamp(fov, 1.0f, 179.0f);
	CalculateProjection();
}

void Camera::CalculateProjection()
{
	// Convert degrees to radians
	float field_of_view_radians = DirectX::XMConvertToRadians(m_FieldOfViewDegrees);

	// Calculate camera's perspective
	m_Projection = DirectX::XMMatrixPerspectiveFovLH(field_of_view_radians, m_AspectRatio, 0.01f, 100.0f);
}

void Camera::Rotate(float pitch_radians, float yaw_radians)
{
	m_PitchRadians += pitch_radians;
	m_YawRadians += yaw_radians;
	m_PitchRadians = std::clamp<float>(m_PitchRadians, -(DirectX::XM_PIDIV2 - 0.1f), DirectX::XM_PIDIV2 - 0.1f);

	CalculateView();
}

void Camera::CalculateView()
{
	// Convert spherical coordinates to a position around the origin.
	const float radius = -m_Distance;
	DirectX::XMMATRIX rotation_matrix = DirectX::XMMatrixRotationRollPitchYaw(m_PitchRadians, m_YawRadians, 0);
	DirectX::XMVECTOR position = DirectX::XMVectorSet(0.0f, 0.0f, radius, 0.0f);
	position = XMVector3TransformCoord(position, rotation_matrix);

	// Calculate camera's view
	DirectX::XMVECTOR eye = position;
	DirectX::XMVECTOR at = DirectX::XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
	DirectX::XMVECTOR up = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
	m_View = DirectX::XMMatrixLookAtLH(eye, at, up);
}