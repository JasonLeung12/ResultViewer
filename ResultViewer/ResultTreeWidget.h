#pragma once
#include <QTreeWidget>
#include <QMap>
#include "HsDataTypes.h"

namespace ResultViewer {
	class ResultTreeWidget : public QTreeWidget
	{
		Q_OBJECT
	public:
		explicit ResultTreeWidget(QWidget* parent = nullptr);
		void updateForTask(const TaskInfo& task);
		void clearTree();

	signals:
		void activeScalarResultChanged(ResultType type);
		void overlayLayerToggled(ResultType type, bool checked);
		void solverLogToggled(bool checked);

	private slots:
		void onItemChanged(QTreeWidgetItem* item, int column);

	private:
		bool m_updating = false;
		QTreeWidgetItem* m_activeScalarItem = nullptr;
		QMap<ResultType, QTreeWidgetItem*> m_resultItems;

		enum ItemKind {
			KindInfo = 0,
			KindLogToggle,
			KindFolder,
			KindScalarResult,
			KindOverlayResult
		};
		void addSummaryItem(const QString& text, bool ok = true);
		void addResultIfAvailiable(QTreeWidgetItem* parent, const QString& text, ResultType type, bool available, bool isOverlay = false);
	};
}


