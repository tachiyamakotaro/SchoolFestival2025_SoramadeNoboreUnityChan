#pragma once
#include "sound/SoundSource.h"

//class Result;
class Loading;

class Title :public IGameObject
{
public:
	Title();
	~Title();

	bool Start();
	void Render(RenderContext& rc);
	void Update();

	//メンバ変数
	SpriteRender  m_spriteRender;
	SoundSource* m_titleBGM;
	SoundSource* m_titleSE;
	Loading* m_loading; // ローディング画面のオブジェクト
	bool	 m_isWaitFadeout = false;
	//Result* score;

};

