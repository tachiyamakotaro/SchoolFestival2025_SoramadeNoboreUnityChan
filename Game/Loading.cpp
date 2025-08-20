#include "stdafx.h"
#include "Loading.h"

namespace
{
	const Vector3	SCALE = Vector3(2.16f, 2.16f, 1.0f);
	const Vector3	POSITIOIN = Vector3(-128.0f, 0.0f, 0.0f);
}

Loading::Loading()
{
}

Loading::~Loading()
{
}

bool Loading::Start()
{
	//スプライトレンダ―の初期化
	m_spriteRender.Init("Assets/modelData/loading.DDS", 1920.0f, 1080.0f);
	m_spriteRender.SetPosition(POSITIOIN);
	m_spriteRender.SetScale(SCALE);
	return true;
}

void Loading::Update()
{
	switch (m_state) {
	case enState_FadeIn:
		m_currentAlpha -= 2.0f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha <= 0.0f) {
			m_currentAlpha = 0.0f;
			m_state = enState_Idle;
		}
		break;
	case enState_FadeOut:
		m_currentAlpha += 2.0f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha >= 1.0f) {
			m_currentAlpha = 1.0f;
			m_state = enState_Idle;
		}
		break;
	case enState_Idle:

		break;
	}
}

void Loading::Render(RenderContext& rc)
{
	if (m_currentAlpha > 0.0f) {
		m_spriteRender.SetMulColor({ 1.0f, 1.0f, 1.0f, m_currentAlpha });
		m_spriteRender.Draw(rc);
	}
}