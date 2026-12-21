#pragma once
#include "HsDataTypes.h"
#include <QString>

namespace ResultViewer {
	class HsProjectLoader
	{
	public:
		static ProjectInfo loadProjectFile(const QString& hsprojFilePath);
		static ProjectInfo scanProjectDirectory(const QString& dirPath);
		static TaskInfo scanTaskDirectory(const QString& taskDir);
		static bool loadTaskData(TaskInfo& task, QString& errorMsg = nullptr);
		static QString formatAnalyzeSequence(uint32_t seqMask);
		static QString formatMeshType(int32_t meshType);
	};
}


