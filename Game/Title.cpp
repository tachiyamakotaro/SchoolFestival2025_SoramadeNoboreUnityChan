#include "stdafx.h"
#include "Title.h"
#include "Score.h"
#include "Game.h"
#include "Guide.h"
#include "Result.h"
#include "SoundManager.h"
#include "Loading.h"

Title::Title()
{

}

Title::~Title()
{
	DeleteGO(m_titleBGM);
}

bool Title::Start()
{
	//タイトル画面の読み込み処理
	m_spriteRender.Init("Assets/modelData/sky_Title02.DDS",1920.0f,1080.0f);
	
	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_titleBGM = sound->PlayingSound(Sound::enSound_TitleBGM);

	m_loading = FindGO<Loading>("loading");

	m_loading->StartFadeIn();

	return true;
}

void Title::Update()
{
	if (m_isWaitFadeout) {
		if (!m_loading->IsFade()) {
			NewGO<Game>(0, "game");
			DeleteGO(this);
		}
	}
	//フェードアウトの処理
	else {
		if (g_pad[0]->IsTrigger(enButtonA))
		{
			//効果音の再生
			SoundManager* sound = FindGO<SoundManager>("soundManager");
			m_titleSE = sound->PlayingSound(Sound::enSound_TitleSE, false);
			m_isWaitFadeout = true;
			m_loading->StartFadeOut();
			//NewGO<Game>(0, "game");

			//DeleteGO(this);
		}
	}

	if (g_pad[0]->IsTrigger(enButtonX))
	{
		//効果音の再生
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_titleSE = sound->PlayingSound(Sound::enSound_TitleSE, false);

		NewGO<Guide>(0, "guide");
		
		DeleteGO(this);
	}

	m_spriteRender.Update();
}

void Title::Render(RenderContext& rc)
{
	//画像を描画する
	m_spriteRender.Draw(rc);
}
