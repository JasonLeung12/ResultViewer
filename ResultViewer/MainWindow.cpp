#include "MainWindow.h"
#include "CoinSceneManager.h"
#include "ResultTreeWidget.h"
#include "LayerTreeWidget.h"
#include "LegendWidget.h"
#include "XYPlotWidget.h"
#include "HsProjectLoader.h"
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
#include <QTimer>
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
					outMin = outMax = val;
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

		auto actProb = tb->addAction(QStringLiteral("结果探针"));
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

		m_rightDock = new QDockWidget(QStringLiteral("日志"), this);
		m_reportView = new QTextEdit(m_rightDock);
		m_reportView->setReadOnly(true);
		m_rightDock->setWidget(m_reportView);
		addDockWidget(Qt::RightDockWidgetArea, m_rightDock);
		m_rightDock->hide();

		//视图区
		QWidget* center = new QWidget(this);
		QVBoxLayout* cLay = new QVBoxLayout(center);
		cLay->setContentsMargins(0, 0, 0, 0);
		cLay->setSpacing(0);

		m_centerStack = new QStackedWidget(center);

		m_quarter = new SIM::Coin3D::Quarter::QuarterWidget(m_centerStack);
		m_quarter->setBackgroundColor(QColor(236, 241, 247, 0));
		m_quarter->setHeadlightEnabled(true);

		m_scene = new CoinSceneManager(this);
		m_scene->attachViewer(m_quarter);
		m_quarter->setNavigationModeFile(QUrl("coin:///scxml/navigation/examiner.xml"));
		connect(m_scene, &CoinSceneManager::partNodeProbed, this, &MainWindow::onNodeProbed);

		m_legend = new LegendWidget;
		OverlayHostWidget* overlayHost = new OverlayHostWidget(m_quarter, m_legend, m_centerStack);

		m_xyPlot = new XYPlotWidget(m_centerStack);
		m_centerStack->addWidget(overlayHost);
		m_centerStack->addWidget(m_xyPlot);
		cLay->addWidget(m_centerStack);

		m_animaBar = new QWidget(center);
		m_animaBar->setFixedHeight(40);
		QHBoxLayout* aLay = new QHBoxLayout(m_animaBar);
		aLay->setContentsMargins(10, 4, 10, 4);

		m_playBtn = new QPushButton(QStringLiteral("播放"), m_animaBar);
		m_playBtn->setCheckable(true);
		m_playBtn->setFixedWidth(68);
		connect(m_playBtn, &QPushButton::toggled, this, &MainWindow::onStepSliderChanged);

		m_stepTimeLabel = new QLabel(QStringLiteral("步: - / -"), m_animaBar);
		m_stepTimeLabel->setMinimumWidth(145);
		QLabel* warpLbl = new QLabel(QStringLiteral("翘曲放大倍率:"), m_animaBar);
		m_warpScaleSpin = new QDoubleSpinBox(m_animaBar);
		m_warpScaleSpin->setRange(0.0, 100.0);
		m_warpScaleSpin->setSingleStep(1.0);
		m_warpScaleSpin->setValue(5.0);
		m_warpScaleSpin->setSuffix(QStringLiteral(" x"));
		connect(m_warpScaleSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::onWarpScaleChanged);

		aLay->addWidget(m_playBtn);
		aLay->addWidget(m_stepSlider, 1);
		aLay->addWidget(m_stepTimeLabel);
		m_animaBar->setEnabled(false);
		cLay->addWidget(m_animaBar);
		setCentralWidget(center);

		m_playTimer = new QTimer(this);
		m_playTimer->setInterval(350);
		connect(m_playTimer, &QTimer::timeout, this, &MainWindow::onPlayTick);

		m_probeLabel = new QLabel(QStringLiteral("就绪"), this);
		statusBar()->addWidget(m_probeLabel, 1);
	}

	void MainWindow::loadProject(const QString& dirPath)
	{
		m_playTimer->stop();
		m_playBtn->setChecked(false);
		m_project = proj;
		m_currentTaskIdx = ResultType::None;
		m_curPartValues.clear();
		m_scene->clearScene();
		m_resultTree->clearTree();
		m_layerTree->clearTree();
		m_legend->clearLegend();
		m_reportView->clear();
		m_animaBar->setEnabled(false);

		populateProjectTree();

		if (m_project.tasks.isEmpty())
		{
			m_probeLabel->setText(QStringLiteral("该工程下没有方案"));
		}
		else
		{
			m_probeLabel->setText(QStringLiteral("工程下的方案已经加载完成"));
		}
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

	void MainWindow::onOpenHsprojFile()
	{
		QString filePath = QFileDialog::getOpenFileName(this, QStringLiteral("选择工程文件(.hsproj)"),
			QString(), QStringLiteral("工程文件(*.hsproj);;所有文件(*)"));
		if (filePath.isEmpty())	return;

		loadProject(HsProjectLoader::loadProjectFile(filePath));
	}

	void MainWindow::onTaskTreeItemDoubleClicked(QTreeWidgetItem* item, int column) 
	{
		if (!item)	return;
		QVariant v = item->data(0, Qt::UserRole);
		if (!v.isValid())	return;
		activateTask(v.toInt());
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
}




