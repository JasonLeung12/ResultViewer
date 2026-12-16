#pragma once
#include <QMainWindow>

class ResultControlPanel;
class Coin3DViewer;
class ColorBarWidget;

class MainWindow : public QMainWindow
{
	Q_OBJECT
public:
	explicit MainWindow(QWidget* parent = nullptr);
	~MainWindow();

private slots:
	void openResultFile();
	void about();

private:
	void createMenu();
	void createActions();
	void createToolBars();
	void createStatusBar();

	ResultControlPanel* resultTreeWidget;
	Coin3DViewer* coin3DViewer;
};

