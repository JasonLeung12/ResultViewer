#include "MainWindow.h"
#include "CoinSceneManager.h"
#include "ResultTreeWidget.h"
#include "LayerTreeWidget.h"
#include <QVBoxLayout>
#include <QStatusBar>
#include <QFileDialog>
#include <QAction>
#include <QMenuBar>
#include <QMessageBox>
#include <QLabel>
#include <QHBoxLayout>
#include <Quarter/QuarterWidget.h>
#include <QSlider>
#include <QSplitter>
#include <QStackedWidget>
#include <QUrl>
#include <QTextEdit>
#include <QTreeWidget>
#include <QToolBar>
#include <QResizeEvent>
#include <QPushButton>
#include <QDoubleSpinBox>
#include <QDockWidget>
#include <algorithm>
#include <cmath>
#include "include/ResultAlgo/test.h"

namespace ResultViewer {
	namespace {
		void computeMinMax(const std::vector<double>& vals, double outMin, double& outMax) {
			bool found = false;
			outMin = 0.0;
			outMax = 1.0;
			for (auto val : vals)
			{
				if (!std::isfinite(val))
					return;
				if (!found)
				{
					outMin = outMax = v;
					found = true;
				}
				else
				{
					outMin = std::min(outMin, val);
					outMax = std::max(outMax, val);
				}
			}
			if (found && std::abs(outMax - outMin) < 1e-12)
			{
				outMax = outMin + 1.0;
			}
		}

		QIcon makeTaskBadgeIcon(int32_t meshType)
		{
			QPixmap pm(16, 16);
			pm.fill(Qt::transparent);
			QPainter p(&pm);
			p.setRenderHint(QPainter::Antialiasing);
			p.setBrush(Qt::white);
			p.setPen(QColor(130, 140, 155));
			p.drawRoundedRect(2, 1, 12, 14, 2, 2);

			QColor dotColor = (meshType == 3) ? QColor(232, 72, 145)
				: (meshType == 1) ? QColor(45, 175, 95)
				: QColor(55, 145, 235);
			p.setPen(Qt::NoPen);
			p.setBrush(dotColor);
			p.drawEllipse(5, 5, 4, 4);
			p.drawEllipse(8, 8, 4, 4);
			return QIcon(pm);
		}

		class OverlayHostWidget :public QWidget {
		public:
			OverlayHostWidget(QWidget* child3D, LegendWidget* legend, QWidget* parent = nullptr)
				: QWidget(parent), m_child(child3D), m_legend(legend)
			{
				auto* lay = new QVBoxLayout(this);
				lay->setContentsMargins(0, 0, 0, 0);
				lay->addWidget(child3D);
				m_legend->setParent(this);
				m_legend->hide();
			}

		protected:
			void resizeEvent(QResizeEvent* ev) override {
				QWidget::resizeEvent(ev);
				if (m_legend)
				{
					m_legend->move(width() - m_legend->width() - 14, 14);
				}
			}

		private:
			QWidget* m_child;
			LegendWidget* m_legend;
		};
	}

	MainWindow::MainWindow(QWidget* parent)
		: QMainWindow(parent)
	{
		setupUi();
		setWindowTitle("Result Viewer");
		resize(1360, 860);
	}

	MainWindow::~MainWindow()
	{

	}

	void MainWindow::onOpenHsprojFile()
	{

	}

	void MainWindow::onGenerateDemoProject()
	{

	}

	void MainWindow::onTaskTreeItemDoubleClicked(QTreeWidgetItem* item, int column) {

	}

	void MainWindow::onActiveResultChanged(ResultType type) {

	}

	void MainWindow::onOverlayToggled(ResultType type, bool checked) {

	}

	void MainWindow::onSolverLogToggled(bool checked)
	{

	}

	void MainWindow::onLayerVisibilityChanged(const LayerVisibilityState& state)
	{

	}

	void MainWindow::onStepSliderChanged(int step) {

	}

	void MainWindow::onPlayToggled(bool playing) {

	}

	void MainWindow::onPlayTick() {

	}

	void MainWindow::onWarpScaleChanged(bool scale) {

	}

	void MainWindow::onNodeProbed(int nodeIndex, int faceIndex, double x, double y, double z) {

	}

	void MainWindow::setupUi()
	{
		auto* fileMenu = menuBar()->addMenu(QStringLiteral("文件(&F)"));
		auto* actOpenProj = fileMenu->addAction(QStringLiteral("打开工程(.hsproj)..."), this, &MainWindow::onOpenHsprojFile);
		fileMenu->addSeparator();

		auto* tb = addToolBar(QStringLiteral("主工具栏"));
		tb->addAction(actOpenProj);
		tb->addSeparator();
		tb->addAction(QStringLiteral("等轴测"), this, [this]() {m_scene->setStandardView("iso"); });
		tb->addAction(QStringLiteral("前视图"), this, [this]() {m_scene->setStandardView("front"); });
		tb->addAction(QStringLiteral("俯视图"), this, [this]() {m_scene->setStandardView("top"); });
		tb->addAction(QStringLiteral("左视图"), this, [this]() {m_scene->setStandardView("left"); });
		tb->addAction(QStringLiteral("居中适配"), this, [this]() {m_scene->fitAll(); });
		tb->addSeparator();

		auto actProb = tb->addAction(QStringLiteral("结果探针"), this);
		actProb->setCheckable(true);
		connect(actProb, &QAction::toggled, this, [this](bool on) {
			m_scene->setProbeEnabled(on);
			m_probeLabel->setText(on ? QStringLiteral("探针模式已开启：左键点击制品表面查询节点结果")
				: QStringLiteral("左键旋转/中键旋转/滚轮缩放"));
			});

		auto* leftDock = new QDockWidget(QStringLiteral("工程与后处理"), this);
		leftDock->setMinimumWidth(310);
		auto* leftSplitter = new QSplitter(Qt::Vertical, leftDock);

		m_projectTree = new QTreeWidget(leftSplitter);
		m_projectTree->setHeaderHidden(true);
		m_projectTree->setAnimated(true);
		connect(m_projectTree, &QTreeWidget::itemDoubleClicked, this, &MainWindow::onTaskTreeItemDoubleClicked);

		m_resultTree = new ResultTreeWidget(leftSplitter);
		connect(m_resultTree, &ResultTreeWidget::activeScalarResultChanged, this, &MainWindow::onActiveResultChanged);
		connect(m_resultTree, &ResultTreeWidget::overlayLayerToggled, this, &MainWindow::onOverlayToggled);
		connect(m_resultTree, &ResultTreeWidget::solverLogToggled, this, &MainWindow::onSolverLogToggled);

		m_layerTree = new LayerTreeWidget(leftSplitter);
		connect(m_layerTree, &LayerTreeWidget::visibilityChanged, this, &MainWindow::onLayerVisibilityChanged);

		leftSplitter->setStretchFactor(0, 2);
		leftSplitter->setStretchFactor(1, 5);
		leftSplitter->setStretchFactor(2, 3);

		leftDock->setWidget(leftSplitter);
		addDockWidget(Qt::LeftDockWidgetArea, leftDock);


	}

	void MainWindow::loadProject(const QString& dirPath)
	{

	}

	void MainWindow::populateProjectTree() {

	}

	void MainWindow::addTreeNodesRecursive(QTreeWidgetItem* parentUi, const ProjectNode& node)
	{

	}

	void MainWindow::activateTask(int taskIndex) {

	}

	void MainWindow::syncLayerVisibilityFromActions()
	{

	}

	void MainWindow::renderCurrentResult() {

	}

	void MainWindow::updateAnimationBar()
	{

	}
}




