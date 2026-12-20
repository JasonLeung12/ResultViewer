#pragma once
#include <QString>
#include <QWidget>

namespace ResultViewer
{
	class LegendWidget : public QWidget
	{
		Q_OBJECT
	public:
		explicit LegendWidget(QWidget* parent = nullptr);
		void setLegend(const QString& title, const QString& unit, double minVal, double maxVal);
		void clearLegend();

	protected:
		void paintEvent(QPaintEvent* event) override;

	private:
		bool m_active = false;
		QString m_title, m_unit;
		double m_min = 0.0, m_max = 0.0;
	};
}


