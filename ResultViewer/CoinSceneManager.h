#pragma once
#include <QObject>
#include <QVector>
#include "HsDataTypes.h"
class SoSeparator;
class SoSwitch;
class SoPerspectiveCamera;
class SoCoordinate3;
class SoIndexedFaceSet;
class SoMaterial;
class SoMaterialBinding;
class SoEventCallBack;

namespace SIM {
	namespace Coin3D {
		namespace Quarter {
			class QuarterWidget;
		}
	}
}

namespace ResultViewer {

	class CoinSceneManager : public QObject
	{
		Q_OBJECT
	public:
		explicit CoinSceneManager(QObject* parent = nullptr);
		~CoinSceneManager();

		void attachViewer(SIM::Coin3D::Quarter::QuarterWidget* viewer);
		void loadTaskGeometry(const TaskInfo& task);
		void clearScene();

		void setPartVisible(bool visible);
		void setWireframeVisible(bool visible);
		void setMeshNodesVisible(bool visible);
		void setRunnerVisible(bool visible);
		void setPipesVisible(bool visible);
		void setMoldVisible(bool visible);
		void setGatesVisible(bool visible);
		void setOrientationVisible(bool visible);
		void setWeldLinesVisible(bool visible);
		void setAirTrapsVisible(bool visible);

		void applyPartNodeColors(const QVector<double>& values, double minVal, double maxVal);
		void applyPartElementColors(const QVector<double>& values, double minVal, double maxVal);
		void resetPartDefaultColor();

		void applyPipeNodeColor(const QVector<double>& values, double minVal, double maxVal);
		void applyPipeElemntColor(const QVector<double>& lineValues, double minVal, double maxVal);
		void resetPipeDefaultColor();

		void applyMoldNodeColor(const QVector<double>& values, double minVal, double maxVal);
		void resetMoldDefaultColor();

		void applyWarpDeformation(const QVector<double>& dispMM, double scaleFactor);
		void resetWarpDeformation();

		void setStandardView(const QString& viewName);
		void fitAll();
		void setProbeEnabled(bool enabled);

	signals:
		void partNodeProbed(int nodeIndex, int faceIndex, double x, double y, double z);

	private:
		static void onMouseEvent(void* userData, SoEventCallBack* cd);
		void buildPartSubgraph(const PartMesh& mesh);
		void buildRunnerSubgraph(const RunnerMesh& runner, const PartMesh& part);
		void buildPipeSubgraph(const CoolingPipeMesh& pipes);
		void buildMoldSubgraph(const MoldSurfaceMesh& mold);
		void buildGatesSubgraph(const QVector<GateInfo>& gates);
		void buildOrientationSubgraph(const PartMesh& runner, const OrientationResult& ori);
		void buildDefectsSubgraph(const PartMesh& runner, const MeltDefectsResult& def);


	private:
		SIM::Coin3D::Quarter::QuarterWidget* m_viewer = nullptr;
		SoSeparator* m_root = nullptr;
		SoPerspectiveCamera* m_camera = nullptr;

		SoSwitch* m_partSwitch = nullptr;
		SoSwitch* m_wireSwitch = nullptr;
		SoSwitch* m_nodePointSwitch = nullptr;

		SoSwitch* m_runnerSwitch = nullptr;
		SoSwitch* m_pipeSwitch = nullptr;
		SoSwitch* m_moldSwitch = nullptr;

		SoSwitch* m_gateSwitch = nullptr;
		SoSwitch* m_oriSwitch = nullptr;
		SoSwitch* m_weldSwitch = nullptr;
		SoSwitch* m_airTrapSwitch = nullptr;

		SoCoordinate3* m_partCoords = nullptr;
		SoIndexedFaceSet* m_partFaces = nullptr;
		SoMaterial* m_partMat = nullptr;
		SoMaterial* m_runnerMat = nullptr;
		SoMaterial* m_pipeMat = nullptr;
		SoMaterial* m_moldMat = nullptr;

		SoMaterialBinding* m_partMatBind = nullptr;
		SoMaterialBinding* m_pipeMatBind = nullptr;
		SoMaterialBinding* m_moldMatBind = nullptr;

		int m_pipeTriNodeCount = 0;
		int m_pipeLineSegCount = 0;
		QVector<Vec3d> m_origPartNodes;
		bool m_probeEnabled = false;
	};
}


