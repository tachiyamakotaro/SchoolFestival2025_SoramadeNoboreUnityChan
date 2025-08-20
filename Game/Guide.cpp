#include "stdafx.h"
#include "Guide.h"
#include "Title.h"
#include "sound/SoundSource.h"
#include "sound/SoundEngine.h"
#include <algorithm>
#include "SoundManager.h"
using namespace std;

Guide::Guide()
{

}

Guide::~Guide()
{

}

void Guide::setGuideState(int value) {
	if (value < MIN_STATE)value = MIN_STATE;
	if (value > MAX_STATE)value = MAX_STATE;
	m_guideState = value;
}

int Guide::getGuideState() const
{
	return 0;
}

bool Guide::Start()
{
	//画像の読み込み
	m_spriteRender.Init("Assets/modelData/guide_morning.DDS",1920.0f,1080.0f);

	//BGM
	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_guideBGM = sound->PlayingSound(Sound::enSound_GuideBGM);

	m_fontRender_Guide01.SetText(L"スターはぜんぶで10こあるよ");
	m_fontRender_Guide01.SetPosition({ 100.0f,-200.0f,0.0f });
	m_fontRender_Guide01.SetScale(1.0f);
	m_fontRender_Guide01.SetColor(g_vec4Yellow);

	m_fontRender_Guide02.SetText(L"60mまでのぼるとゲームクリア\n速く上るとポイントゲット！");
	m_fontRender_Guide02.SetPosition({ -250.0f, -100.0f,0.0f });
	m_fontRender_Guide02.SetScale(1.0f);
	m_fontRender_Guide02.SetColor(g_vec4Yellow);

	return true;
}

void Guide::Update()
{
	if (g_pad[0]->IsTrigger(enButtonRight)) {
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_guideSE = sound->PlayingSound(Sound::enSound_GuideSE, false);
		m_guideState += 1;
	}
	if (g_pad[0]->IsTrigger(enButtonLeft)) {
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_guideSE = sound->PlayingSound(Sound::enSound_GuideSE, false);
		m_guideState -= 1;
	}

	switch (m_guideState) {
	case 1:
		m_spriteRender.Init("Assets/modelData/guide_morning.DDS",1920.0f,1080.0f);
		m_guideRenderFlag01 = true;
		m_guideRenderFlag02 = false;
		
		break;
	case 2:
		m_spriteRender.Init("Assets/modelData/guide_evening.DDS", 1920.0f, 1080.0f);
		m_guideRenderFlag01 = false;
		m_guideRenderFlag02 = true;
		
		break;
	case 3:
		m_spriteRender.Init("Assets/modelData/guide_night.DDS", 1920.0f, 1080.0f);
		m_guideRenderFlag01 = false;
		m_guideRenderFlag02 = false;
		if (g_pad[0]->IsTrigger(enButtonX)) {
			//効果音の再生
			SoundManager* sound = FindGO<SoundManager>("soundManager");
			m_guideSE = sound->PlayingSound(Sound::enSound_GuideSE, false);

			NewGO<Title>(0);
			DeleteGO(m_guideBGM);
			DeleteGO(this);
		}
		break;
	default:
		if (m_guideState < 1) {
			m_guideState = 1;
		}
		else if (m_guideState > 3) {
			m_guideState = 3;
		}
		break;
	}
	
}

void Guide::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
	if (m_guideRenderFlag02 == true) {
		m_fontRender_Guide02.Draw(rc);
	}
	if (m_guideRenderFlag02 == false) {

	}

	if (m_guideRenderFlag01 == true) {
		m_fontRender_Guide01.Draw(rc);
	}
	if (m_guideRenderFlag01 == false) {

	}
}