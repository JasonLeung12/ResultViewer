#include "Coin3DViewer.h"
#include <QTimer>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QHash>
#include <QPoint>
#include <QtMath>
#include <Inventor/SoDB.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoCamera.h>
#include <Inventor/SoSceneManager.h>

namespace {
	struct MouseInteractionState {
		QPoint lastPos;
		Qt::MouseButton activeButton = Qt::NoButton;
		SbVec3f focalPoint = SbVec3f(0.0f, 0.0f, 0.0f);
	};

	QHash<const Coin3DViewer*, MouseInteractionState> g_interactionStates;
	
	void sceneRenderCallBack(void* userData, SoSceneManager*)
	{
		auto* viewer = static_cast<Coin3DViewer*>(userData);
		if(viewer) {
			viewer->update();
		}
	}
}

Coin3DViewer::Coin3DViewer(QWidget* parent)
	:QOpenGLWidget(parent), sceneManager(nullptr), camera(nullptr), rootSeparator(nullptr), renderTimer(new QTimer(this))
{
	if(!SoDB::isInitialized()) {
		SoDB::init();
	}
}