#include "MainWindow.h"
#include "Coin3DViewer.h"
#include "ResultControlPanel.h"
#include <QVBoxLayout>
#include <QStatusBar>
#include <QFileDialog>
#include <QAction>
#include <QMenuBar>
#include "include/ResultAlgo/test.h"


MainWindow::MainWindow(QWidget* parent)
	: QMainWindow(parent)
{
	setWindowTitle("Result Viewer");
	resize(800, 600);

	QWidget* centralWidget = new QWidget(this);
	QVBoxLayout* layout = new QVBoxLayout(centralWidget);
	
	resultTreeWidget = new ResultControlPanel();
	coin3DViewer = new Coin3DViewer();

	layout->addWidget(resultTreeWidget);
	layout->addWidget(coin3DViewer);

	setCentralWidget(centralWidget);

	createMenu();
	createToolBars();
	int sum = addSum(3, 5);

	statusBar()->showMessage("Ready");
}

MainWindow::~MainWindow()
{

}

void MainWindow::createMenu()
{
	QMenu* toolMenu = menuBar()->addMenu(tr("&Tools"));
	QAction* openAction = new QAction(tr("&打开工程"), this);
	connect(openAction, &QAction::triggered, this, &MainWindow::openResultFile);
}

void MainWindow::createActions()
{

}

void MainWindow::createToolBars()
{
	QToolBar* toolBar = addToolBar(tr("Tools"));
	QAction* openAction = new QAction(tr("&打开工程"), this);
	connect(openAction, &QAction::triggered, this, &MainWindow::openResultFile);
}

void MainWindow::createStatusBar()
{

}

void MainWindow::openResultFile()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("打开工程"), "", tr("工程文件 (*.hsproj);;All Files (*)"));
	if(!fileName.isEmpty())
	{
		
	}
}

void MainWindow::about()
{

}