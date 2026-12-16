#pragma once

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <Inventor/SoDB.h>

class QTimer;
class QMouseEvent;
class QWheelEvent;
class SoSceneManager;
class SoCamera;
class SoSeparator;
class SbVec3f;

class Coin3DViewer : public QOpenGLWidget, protected QOpenGLFunctions
{
	Q_OBJECT
public:
	explicit Coin3DViewer(QWidget* parent = nullptr);
	~Coin3DViewer();

	void loadScene(const QString& filePath);
	void setCameraPosition(const SbVec3f& position, const SbVec3f& lookAt);
	void updateScene();

protected:
	void initializeGL() override;
	void resizeGL(int w, int h) override;
	void paintGL() override;

	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	void wheelEvent(QWheelEvent* event) override;
	void mouseReleaseEvent(QMouseEvent* event) override;

private:
	SoSceneManager* sceneManager;
	SoCamera* camera;
	SoSeparator* rootSeparator;
	QTimer* renderTimer;

private slots:
	void onRenderTimeOut();
};

