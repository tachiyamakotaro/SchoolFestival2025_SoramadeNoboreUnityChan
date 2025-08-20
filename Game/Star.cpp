#include "stdafx.h"
#include "Star.h"
#include "Player.h"
#include "Score.h"
#include "Transform.h"
#include "SoundManager.h"

Star::Star()
{
	m_transform = new Transform;

	//☆のモデルを読み込む
	m_modelRender.Init("Assets/modelData/star.tkm");

	/*g_soundEngine->ResistWaveFileBank(2, "Assets/sound/get.wav");
	g_soundEngine->ResistWaveFileBank(9, "Assets/sound/AS_1505335_オノマトペ＿キラキラ09-1（長）.wav");*/

	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_starSE = sound->PlayingSound(Sound::enSound_StarSE, true, 0.0f);

	player = FindGO<Player>("player");
	score = FindGO<Score>("score");
}

Star::~Star()
{
	delete m_transform;
}

bool Star::Start()
{
	

	return true;
}

void Star::Update()
{
	//移動処理
	Move();

	//回転処理
	Rotation();

	//絵描きさんの更新処理
	m_modelRender.Update();

	//Vector3 diff = player->GetPosition() - m_transform->m_localPosition;

	Vector3 diff = player->m_position - m_position;
	
	float dist = diff.Length();

	// 音量制御
	float maxDist = 700.0f;
	float minDist = 100.0f;
	float volume = 1.0f - ((dist - minDist) / (maxDist - minDist));
	if (volume < 0.0f) {
		volume = 0.0f;
	}
	else if (volume > 2.0f) {
		volume = 2.0f;
	}

	m_starSE->SetVolume(volume * 2.0f); // 音量調整

	//m_starTimer -= 1.0f * g_gameTime->GetFrameDeltaTime();
	
	if (diff.Length() <= 170.0f)
	{
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_starGetSE = sound->PlayingSound(Sound::enSound_StarGetSE, false);
		score->m_starCount += 1;
		DeleteGO(m_starSE);
		DeleteGO(this);
	}
}

void Star::Move()
{
	if (m_moveState == 0)
	{
		m_position.y += 1.0f;
	}
	else if (m_moveState == 1)
	{
		m_position.y -= 1.0f;
	}

	if (m_position.y >= m_firstPosition.y + 30.0f)
	{
		m_moveState = 1;
	}
	else if (m_position.y <= m_firstPosition.y - 30.0f)
	{
		m_moveState = 0;
	}
	//絵描きさんに座標を教える
	m_modelRender.SetPosition(m_position);
}

void Star::Rotation()
{
	m_rotation.AddRotationDegY(5.0f);

	m_modelRender.SetRotation(m_rotation);
}

void Star::Render(RenderContext& rc)
{
	//☆を描画する
	m_modelRender.Draw(rc);
}

///<summary>
	///座標を設定
	/// </summary>
	/// <param name="position">座標。</param>
//void Star::SetPosition(const Vector3& position)
//{
//	//m_transform->m_localPosition = position;
//}