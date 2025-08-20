#pragma once
class Player;
class Game;
class Transform;

class FreelyFloor :public IGameObject
{
public:
	FreelyFloor();
	~FreelyFloor() override;
	bool Start() override;
	void Update() override;
	void Render(RenderContext&rc) override;
	///<summary>
	///ç¿ïWÇê›íË
	/// </summary>
	/// <param name="position">ç¿ïWÅB</param>
	void SetPosition(const Vector3& position)
	{
		m_position = position;
	}
	///<summary>
	///à⁄ìÆèàóù
	/// </summary>
	void Move();
	Vector3					m_firstPosition;
	Vector3					m_position;
	ModelRender				m_modelRender;
	Player* m_player = nullptr;
	PhysicsStaticObject		m_physicsStaticObject;
	CollisionObject* m_collisionObject = nullptr;
	Game* m_game;
	Vector3 moveSpeed = Vector3::Zero;
	enum enMovingFloorState
	{
		enMovingFloorState_MovingUp,
		enMovingFloorState_MovingRight,
		enMovingFloorState_MovingDown,
		enMovingFloorState_MovingLeft
	};
	enMovingFloorState		m_movingFloorState = enMovingFloorState_MovingUp;

	//Transform* m_transform = nullptr;

};

