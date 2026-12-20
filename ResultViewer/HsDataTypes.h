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

	struct PartMesh
	{

	};

	struct RunnerMesh
	{

	};

	struct CoolingPipeMesh
	{

	};

	struct MoldSurfaceMesh
	{

	};

	struct GateInfo
	{

	};

	struct LayerNode
	{

	};

	struct MeltDefectsResult
	{

	};

	struct OrientationResult
	{

	};

	struct TaskInfo {
		QString taskDir, taskName, baseStem;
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
		Flow_V2PPressure
	};
}