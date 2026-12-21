#include "LayerTreeWidget.h"

namespace ResultViewer {
	namespace {
		constexpr int RoleLayerType = Qt::UserRole + 1;
	}
	LayerTreeWidget::LayerTreeWidget(QWidget* parent)
		:QWidget(parent)
	{

	}
	void LayerTreeWidget:: updateForTask(const TaskInfo& task)
	{

	}
	void LayerTreeWidget::clearLayers()
	{

	}

	//LayerVisibilityState LayerTreeWidget::currentVisibility()
	//{
	//	return LayerVisibilityState{};
	//}

	void LayerTreeWidget::onItemChanged(QTreeWidgetItem* item, int column)
	{

	}

	void LayerTreeWidget::onShowAll()
	{

	}

	void LayerTreeWidget::onHideAll()
	{

	}

	void LayerTreeWidget::buildFromLayerNode(QTreeWidgetItem* patent, const LayerNode& node)
	{

	}

	void LayerTreeWidget::buildDefaultLayer(const TaskInfo& task)
	{

	}

	void LayerTreeWidget::propagateToChildren(QTreeWidgetItem* item, Qt::CheckState state)
	{

	}

	void LayerTreeWidget::updateParentStates(QTreeWidgetItem* item)
	{

	}

	void LayerTreeWidget::emitCurrentVisibility()
	{

	}
}