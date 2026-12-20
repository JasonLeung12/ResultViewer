#include "CoinSceneManager.h"
#include "ColorMap.h"

#include <Quarter/QuarterWidget.h>
#include <Inventor/SoPickedPoint.h>
#include <Inventor/actions/SoGLRenderAction.h>
#include <Inventor/details/SoFaceDetail.h>
#include <Inventor/events/SoMouseButtonEvent.h>
#include <Inventor/nodes/SoCone.h>
#include <Inventor/nodes/SoCoordinate3.h>
#include <Inventor/nodes/SoDirectionalLight.h>
#include <Inventor/nodes/SoDrawStyle.h>
#include <Inventor/nodes/SoEventCallback.h>
#include <Inventor/nodes/SoIndexedFaceSet.h>
#include <Inventor/nodes/SoIndexedLineSet.h>
#include <Inventor/nodes/SoMaterial.h>
#include <Inventor/nodes/SoMaterialBinding.h>
#include <Inventor/nodes/SoPerspectiveCamera.h>
#include <Inventor/nodes/SoPointSet.h>
#include <Inventor/nodes/SoPolygonOffset.h>
#include <Inventor/nodes/SoRotation.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoShapeHints.h>
#include <Inventor/nodes/SoSwitch.h>
#include <Inventor/nodes/SoTranslation.h>
#include <algorithm>
#include <cmath>

namespace ResultViewer
{
	CoinSceneManager::CoinSceneManager(QObject* parent)
		:QObject(parent)
	{

	}
	CoinSceneManager::~CoinSceneManager()
	{
		if (m_root)
		{
			m_root->unref();
			m_root = nullptr;
		}
	}

	void CoinSceneManager::attachViewer(SIM::Coin3D::Quarter::QuarterWidget* viewer)
	{

	}

	void CoinSceneManager::loadTaskGeometry(const TaskInfo& task)
	{

	}
	void CoinSceneManager::clearScene()
	{

	}
	void CoinSceneManager::setPartVisible(bool visible)
	{

	}
	void CoinSceneManager::setWireframeVisible(bool visible)
	{

	}
	void CoinSceneManager::setMeshNodesVisible(bool visible)
	{

	}
	void CoinSceneManager::setRunnerVisible(bool visible)
	{

	}
	void CoinSceneManager::setPipesVisible(bool visible)
	{

	}
	void CoinSceneManager::setMoldVisible(bool visible)
	{

	}
	void CoinSceneManager::setGatesVisible(bool visible)
	{

	}
	void CoinSceneManager::setOrientationVisible(bool visible)
	{

	}
	void CoinSceneManager::setWeldLinesVisible(bool visible)
	{

	}
	void CoinSceneManager::setAirTrapsVisible(bool visible)
	{

	}
	void CoinSceneManager::applyPartNodeColors(const QVector<double>& values, double minVal, double maxVal)
	{

	}
	void CoinSceneManager::applyPartElementColors(const QVector<double>& values, double minVal, double maxVal)
	{

	}
	void CoinSceneManager::resetPartDefaultColor()
	{

	}
	void CoinSceneManager::applyPipeNodeColor(const QVector<double>& values, double minVal, double maxVal)
	{

	}
	void CoinSceneManager::applyPipeElemntColor(const QVector<double>& lineValues, double minVal, double maxVal)
	{

	}
	void CoinSceneManager::resetPipeDefaultColor()
	{

	}
	void CoinSceneManager::applyMoldNodeColor(const QVector<double>& values, double minVal, double maxVal)
	{

	}
	void CoinSceneManager::resetMoldDefaultColor()
	{

	}
	void CoinSceneManager::applyWarpDeformation(const QVector<double>& dispMM, double scaleFactor)
	{

	}
	void CoinSceneManager::resetWarpDeformation()
	{

	}
	void CoinSceneManager::setStandardView(const QString& viewName)
	{

	}
	void CoinSceneManager::fitAll()
	{

	}
    void CoinSceneManager::setProbeEnabled(bool enabled)
	{

	}

	void CoinSceneManager::onMouseEvent(void* userData, SoEventCallBack* cd)
	{

	}
	void CoinSceneManager::buildPartSubgraph(const PartMesh& mesh)
	{

	}
	void CoinSceneManager::buildRunnerSubgraph(const RunnerMesh& runner, const PartMesh& part)
	{

	}
	void CoinSceneManager::buildPipeSubgraph(const CoolingPipeMesh& pipes)
	{

	}
	void CoinSceneManager::buildMoldSubgraph(const MoldSurfaceMesh& mold)
	{

	}
	void CoinSceneManager::buildGatesSubgraph(const QVector<GateInfo>& gates)
	{

	}
	void CoinSceneManager::buildOrientationSubgraph(const PartMesh& runner, const OrientationResult& ori)
	{

	}
	void CoinSceneManager::buildDefectsSubgraph(const PartMesh& runner, const MeltDefectsResult& def)
	{

	}
}