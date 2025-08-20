#pragma once
class Loading : public IGameObject
{
	public:
	Loading();
	~Loading();
	bool Start() override;
	void Render(RenderContext& rc) override;
	void Update() override;

	void StartFadeIn()
	{
		m_state = enState_FadeIn;
	}
	void StartFadeOut()
	{
		m_state = enState_FadeOut;
	}

	bool IsFade() const
	{
		return m_state != enState_Idle;
	}
	float GetCurrentAlpha() const
	{
		return m_currentAlpha;
	}

private:
	enum EnState {
		enState_FadeIn,			//フェードイン中。
		enState_FadeOut,		//フェードアウト中。
		enState_Idle,			//アイドル中。
	};
	SpriteRender	m_spriteRender;				//スプライトレンダ―。
	EnState			m_state = enState_Idle;		//状態。
	float			m_currentAlpha = 1.0f;		//現在のα値。ここを変更すると画像が透明になる。
};





