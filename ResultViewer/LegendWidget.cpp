#include "LegendWidget.h"

namespace ResultViewer
{
	LegendWidget::LegendWidget(QWidget* parent)
		:QWidget(parent)
	{
		setAttribute(Qt::WA_TransparentForMouseEvents);
		setFixedSize(165, 290);
	}

	void LegendWidget::setLegend(const QString& title, const QString& unit, double minVal, double maxVal)
	{

	}

	void LegendWidget::clearLegend()
	{

	}

	void LegendWidget::paintEvent(QPaintEvent* event)
	{

	}
}