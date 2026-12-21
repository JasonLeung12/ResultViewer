#pragma once
#include<QWidget>
#include "HsDataTypes.h"

namespace ResultViewer {
	class XYPlotWidget : public QWidget
	{
		Q_OBJECT
	public:
		explicit XYPlotWidget(QWidget* parent = nullptr);
		void setPlotData(XYPlotData& data);

	protected:
		void paintEvent(QPaintEvent* event) override;

	private:
		XYPlotData m_data;
	};
}


