#pragma once
#include"sound/SoundSource.h"

class Guide:public IGameObject
{
public:
	Guide();
	~Guide();

	bool Start();
	void Update();
	void Render(RenderContext& rc);
	//ƒƒ“ƒo•Ï”
	SoundSource* m_guideBGM;
	SoundSource* m_guideSE;

	SpriteRender m_spriteRender;
	FontRender m_fontRender_Guide01;
	FontRender m_fontRender_Guide02;
	bool m_guideRenderFlag01;
	bool m_guideRenderFlag02;
	int m_guideState =1;
	static constexpr int MIN_STATE = 1; //ãŒÀ‚Æ‰ºŒÀ‚Ìİ’è
	static constexpr int MAX_STATE = 3; //ãŒÀ‚Æ‰ºŒÀ‚Ìİ’è
	
	void setGuideState(int value); //ãŒÀ‚Æ‰ºŒÀ‚Ìİ’è
	int getGuideState() const; //ãŒÀ‚Æ‰ºŒÀ‚Ìİ’è
};

