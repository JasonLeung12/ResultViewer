#include "ResultTreeWidget.h"

//后者相较于前者的优点：有作用域;可以取地址和引用;前者编译器报错信息里看到的只展开后的内容，不易定位，后者在调试器中可以显示变量名
#define RoleKind (Qt::UserRole + 1);
namespace ResultViewer {
	namespace {
		constexpr int RoleResultType = Qt::UserRole + 2;
	}


	ResultTreeWidget::ResultTreeWidget(QWidget* parent)
		:QTreeWidget(parent)
	{
		setHeaderHidden(true);
		setAnimated(true);
		setIndentation(16);
		connect(this, &QTreeWidget::itemChanged, this, &ResultTreeWidget::onItemChanged);
	}

	void ResultTreeWidget::clearTree()
	{
		m_updating = true;
		clear();
		m_resultItems.clear();
		m_activeScalarItem = nullptr;
		m_updating = false;
	}

	void ResultTreeWidget::addSummaryItem(const QString& text, bool ok)
	{
		QTreeWidgetItem* item = new QTreeWidgetItem(this);
		item->setText(0, text);
		item->setData(0, Qt::UserRole + 1, KindInfo);
		item->setIcon(0, style()->standardIcon(ok ? QStyle::SP_DialogApplyButton : QStyle::SP_FileIcon));
	}

	void ResultTreeWidget::addResultIfAvailiable(QTreeWidgetItem* parent, const QString& text, ResultType type,
		bool available, bool isOverlay)
	{
		if (!available) return;
		QTreeWidgetItem* item = new QTreeWidgetItem(parent);
		item->setText(0, text);
		//item->setData(0, RoleKind, isOverlay ? KindOverlayResult : KindScalarResult);
		item->setData(0, RoleResultType, static_cast<int>(type));
		item->setFlags(Qt::ItemIsEditable | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
		item->setCheckState(0, Qt::Unchecked);
		m_resultItems[type] = item;
	}

	void ResultTreeWidget::updateForTask(const TaskInfo& task)
	{

	}

	void ResultTreeWidget::onItemChanged(QTreeWidgetItem* item, int column)
	{

	}

}