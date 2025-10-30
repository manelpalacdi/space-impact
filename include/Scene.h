#pragma once

class Scene
{
private:

protected:
	bool isActive = false;

public:
	Scene();
	virtual ~Scene() = default;
	virtual void EnterScene() = 0;
	virtual void UpdateScene(float deltaTime) = 0;
	virtual void ExitScene() = 0;
	virtual void DrawScene() = 0;
	bool IsActive() const;
};