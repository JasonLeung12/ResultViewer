#pragma once
#include <QWidget>
#include "HsDataTypes.h"

class QTreeWidget;
class QTreeWidgetItem;

namespace ResultViewer {

	struct LayerVisibilityState {
		bool showPart = true;
		bool showWire = false;
		bool showNodes = false;
		bool showRunner = true;
		bool showPipe = true;
		bool showGate = true;
		bool showMode = false;
	};

	class LayerTreeWidget : public QWidget
	{
		Q_OBJECT
	public:
		explicit LayerTreeWidget(QWidget* parent = nullptr);

		void updateForTask(const TaskInfo& task);
		void clearLayers();
		//LayerVisibilityState currentVisibility() const;

	signals:
		void visibilityChanged(const ResultViewer::LayerVisibilityState& state);

	private slots:
		void onItemChanged(QTreeWidgetItem* item, int column);
		void onShowAll();
		void onHideAll();

	private:
		void buildFromLayerNode(QTreeWidgetItem* patent, const LayerNode& node);
		void buildDefaultLayer(const TaskInfo& task);
		void propagateToChildren(QTreeWidgetItem* item, Qt::CheckState state);
		void updateParentStates(QTreeWidgetItem* item);
		void emitCurrentVisibility();

	private:
		QTreeWidget* m_tree = nullptr;
		bool m_updating = false;
	};
}


