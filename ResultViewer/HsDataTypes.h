#pragma once
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>
#include <cstdint>
#include <limits>

namespace ResultViewer {
	struct Vec3d{
		double x = 0.0;
		double y = 0.0;
		double z = 0.0;
	};
	struct TriElement
	{
		int32_t n[3] = { 0, 0, 0 };
		int32_t type = 0;
		double thickness = 0.0;
	};

	struct HsStandardHeader
	{
		QString company, sysName, fileExt, sysVer, fileVerstr;
		int majorVer = 0;
		bool valid = false;
	};

	struct PartMesh
	{
		int32_t nCavity = 0, nTotalNode = 0, nTotalEle = 0, meshTypeFlag = 0;
		QVector<int32_t> cavityNodeOffsets, cavityEleOffsets;
		QVector<Vec3d> nodes;
		QVector<TriElement> elements;
		QVector<int32_t> matchNode;
		QVector<double> nodeThickness;
		double avgThickness = 0.0, matchRetio = 0.0;
		bool loaded = false;
	};

	struct RunnerGateLink
	{
		int32_t cavityIdx = 0, runnerNodeIdx = 0, partNodeIdx = 0;
	};

	struct RunnerElement
	{
		int32_t n1 = 0, n2 = 0, type = 1, coldHotType = 0;
		double d1 = 4.0, t1 = 0.0, a1 = 0.0, simRatio = 1.0, d2 = 4.0, t2 = 4.0, hotTemp = 0.0;
		Vec3d normal{ 0,0,1 };
	};

	struct RunnerMesh
	{
		int32_t nNode = 0, nEle = 0, nInlet = 0, nGate = 0;
		QVector <RunnerGateLink> gates;
		QVector<Vec3d> nodes;
		QVector<RunnerElement> elements;
		QVector<int32_t> inletNodes;
		bool loaded = false;
	};

	struct PipeLineElement
	{
		int32_t n1 = 0, n2 = 0, type = 1;
		double radius = 4.0;
	};

	struct CoolingPipeMesh
	{
		int32_t nVircuits = 0, nAnalysisTriNodes = 0, nAnalysisTriEles = 0;
		QVector<Vec3d> lineNodes, triNodes;
		QVector<PipeLineElement> lineElements;
		QVector<TriElement> triElements;
		bool loaded = false;
	};

	struct MoldSurfaceMesh
	{
		QVector<Vec3d> nodes;
		QVector<TriElement> elements;
		bool loaded = false;
	};

	struct GateInfo
	{
		int32_t cavityIdx = 0, flag = 0, faceIdx = -1, nodeIdx = -1;
		Vec3d pos;
		Vec3d normal{ 0,0,1 };
	};

	struct LayerNode
	{
		int32_t id = 0;
		QString name;
		int32_t layerType = 2;
		int32_t contentType = 4;
		int32_t geomType = 1;
		QVector<int32_t> itemGeomTypes;
		bool defaultChecked = true;
		QVector<LayerNode> children;
	};

	struct TransientStepData
	{
		int stepIndex = 0;
		double time = 0.0;
		QVector<double> nodeFillTime, nodePressure, nodeTemp, nodeDensity;
		QVector<double> nodeShearRate, nodeShearStress, nodeFrozenThick, nodeVelocity;
		QVector<double> eleVelocity, eleFrozenRatio, eleStrain;
	};

	struct XYSeries
	{
		QString name;
		QVector<double> x;
		QVector<double> y;
	};

	struct XYPlotData
	{
		QString title;
		QString xLabel;
		QString yLabel;
		QVector<XYSeries> series;
		bool valid = false;
	};

	struct SteadyCoolingResult
	{

	};

	struct StressWarpResult
	{

	};

	struct MeltDefectsResult
	{
		bool loaded = false;
		QVector<QVector<int32_t>> weldLines;
		QVector<int32_t> airTrapNodes;
	};

	struct OrientationResult
	{
		bool loaded;
		QVector<double> eleFillTime, dirX, dirY;
	};

	struct TaskResults
	{
		bool hasNft = false, hasV2p = false, hasTfn = false, hasOf = false, hasPk = false, hasOtp = false;
		double totalFillTime = 0.0, packDuration = 0.0;
		QVector<double> nftFillTime, v2pPressure, flowFrontTemp, sinkIndex;
		QVector<TransientStepData> ofSteps, pkSteps;
		OrientationResult orientation;
		MeltDefectsResult defects;
		XYPlotData pressureXY, injPressureXY, clampForceXY, shrinkageXY;
		SteadyCoolingResult steady;
		StressWarpResult stressWarp;
		QString reportText;
	};

	struct TaskInfo {
		QString taskDir, taskName, baseStem;
		int32_t meshType = 2, meshUnit = 0, processType = 0, analyzeStatus = 0;
		uint32_t analyzeSeqValue = 0;
		QMap<QString, QString> detectedFiles;
		QStringList ofFileList, pkFileList, snFileList;
		bool is3DFlowFiles = false;
		QString polymerDesc, solveLogText;
		bool hasPrc = false, hasLayerFile = false;
		LayerNode rootLayer;
		PartMesh partMesh;
		RunnerMesh runnerMesh;
		CoolingPipeMesh pipeMesh;
		MoldSurfaceMesh moldMesh;
		QVector<GateInfo> gates;
		TaskResults results;
		bool loaded = false;
	};

	struct ProjectNode
	{
		QString name, dirPath;
		bool isTask = false;
		int taskIndex = -1;
		QVector<ProjectNode> children;
	};

	struct ProjectInfo
	{
		QString projectDir, projectName, hsprojFile;
		ProjectNode rootNode;
		QVector<TaskInfo> tasks;
	};


	enum class ResultType {
		None = 0,
		Flow_FillTime,
		Flow_V2PPressure, Flow_FrontTemp, Flow_HoldPressure, Flow_VolShrinkEject,
		Flow_ShearRateBulk, Flow_InjPressureXY, Flow_Density, Flow_ResidualStress1, Flow_ResidualStress2,
		Flow_TimeToEject, Flow_FrozenFraction, Flow_AvgVelocity, Flow_SkinOrientation, Flow_AirTraps,
		Flow_ClampForceXY, Flow_Pressure, Flow_PressureXY, Flow_Temperature, Flow_WallShearStress,
		Flow_SinkMarkIndex, Flow_VolShrinkage, Flow_VolShrinkageXY, Flow_SinkMarkEst,
		Flow_SinkMarkShaded, Flow_WeldLines,
		Cool_MoldTemp, Cool_PartTemp, Cool_TempDiff, Cool_HeatFlux, Cool_CoolingTime,
		Cool_PipeWallTemp, Cool_CoolantVelocity, Cool_CircuitEfficiency, Cool_MoldExtTemp,
		Warp_Total, Warp_X, Warp_Y, Warp_Z
	};

	inline double quietNaN()
	{
		return std::numeric_limits<double>::quiet_NaN();
	}
}