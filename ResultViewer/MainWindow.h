#pragma once
#include <QMainWindow>
#include "HsDataTypes.h"
#include "LayerTreeWidget.h"

class CoinSceneManager;
class LegendWidget;
class ResultTreeWidget;
class XYPlotWidget;
class LayerTreeWidget;

class QLabel;
class QPushButton;
class QSlider;
class QDoubleSpinBox;
class QStackedWidget;
class QTextEdit;
class QTimer;
class QTreeWidget;
class QTreeWidgetItem;

namespace SIM{
namespace Coin3D {
namespace Quarter{
	class QuarterWidget;
}
}
}

namespace ResultViewer {
	class CoinSceneManager;
	class LegendWidget;
	class ResultTreeWidget;
	class XYPlotWidget;


	class MainWindow : public QMainWindow
	{
		Q_OBJECT
	public:
		explicit MainWindow(QWidget* parent = nullptr);
		~MainWindow() override;

	private slots:
		void onOpenHsprojFile();
		void onTaskTreeItemDoubleClicked(QTreeWidgetItem* item, int column);
		void onActiveResultChanged(ResultType type);
		void onOverlayToggled(ResultType type, bool checked);
		void onSolverLogToggled(bool checked);
		void onLayerVisibilityChanged(const LayerVisibilityState& state);
		void onStepSliderChanged(int step);
		void onPlayToggled(bool playing);
		void onPlayTick();
		void onWarpScaleChanged(bool scale);
		void onNodeProbed(int nodeIndex, int faceIndex, double x, double y, double z);

	private:
		void setupUi();
		void loadProject(const QString& dirPath);
		void populateProjectTree();
		void addTreeNodesRecursive(QTreeWidgetItem* parentUi, const ProjectNode& node);
		void activateTask(int taskIndex);
		void syncLayerVisibilityFromActions();
		void renderCurrentResult();
		void updateAnimationBar();

	private:
		ProjectInfo m_project;
		int m_currentTaskIdx = -1;
		ResultType m_activeResult = ResultType::None;

		//‰÷»æ
		SIM::Coin3D::Quarter::QuarterWidget* m_quarter = nullptr;
		CoinSceneManager* m_scene = nullptr;
		LegendWidget* m_legend = nullptr;
		XYPlotWidget* m_xyPlot = nullptr;
		QTextEdit* m_reportView = nullptr;
		QDockWidget* m_rightDock = nullptr;
		QStackedWidget* m_centerStack = nullptr;

		QTreeWidget* m_projectTree = nullptr;
		ResultTreeWidget* m_resultTree = nullptr;
		LayerTreeWidget* m_layerTree = nullptr;

		QWidget* m_animaBar = nullptr;
		QPushButton* m_playBtn = nullptr;
		QSlider* m_stepSlider = nullptr;
		QLabel* m_stepTimeLabel = nullptr;
		QDoubleSpinBox* m_warpScaleSpin = nullptr;
		QLabel* m_probeLabel = nullptr;
		QTimer* m_playTimer = nullptr;

		QVector<double> m_curPartValues;
		bool m_curIsElementField = false;
		QString m_curResultName;
		QString m_curResultUnit;
	};
}



