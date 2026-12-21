#include "XYPlotWidget.h"
#include <QPainter>
#include <QPainterPath>

namespace ResultViewer
{
	XYPlotWidget::XYPlotWidget(QWidget* parent)
		:QWidget(parent)
	{
		setMinimumSize(400, 300);
	}

	XYPlotWidget::XYPlotWidget()
	{

	}

	void XYPlotWidget::setPlotData(XYPlotData& data)
	{
		m_data = data;
		update();
	}

	void XYPlotWidget::paintEvent(QPaintEvent*)
	{
		QPainter p(this);
		p.setRenderHint(QPainter::Antialiasing);
		p.fillRect(rect(), Qt::white);

		if (!m_data.valid || m_data.series.isEmpty() || m_data.series[0].x.isEmpty())
		{
			p.setPen(QColor(120, 130, 140));
			p.drawText(rect(), Qt::AlignCenter, QStringLiteral("当前曲线结果无有效数据"));
			return;
		}

		QRect pr = rect().adjust(74, 48, -32, -52);
		if (pr.width() < 40 || pr.height() < 40)	return;

		double minX = 1e30, maxX = -1e30, minY = 1e30, maxY = -1e30;
		for (const auto& s : m_data.series)
		{
			for (int i = 0; i < s.x.size(); i++)
			{
				minX = std::min(minX, s.x[i]);
				maxX = std::max(maxX, s.x[i]);
				minY = std::min(minY, s.y[i]);
				maxY = std::max(maxY, s.y[i]);
			}
		}
		if (maxY - minY < 1e-9) maxY = minY + 1.0;
		if (maxX - minX < 1e-9) maxX = minX + 1.0;

		double padY = (maxY - minY) * 0.08;
		minY = std::min(0.0, minY - padY);
		maxY += padY;

		QFont tf = font();
		tf.setBold(true);
		tf.setPointSize(11);
		p.setFont(tf);
		p.setPen(QColor(30, 40, 55));
		p.drawText(QRect(0, 10, width(), 28), Qt::AlignCenter, m_data.title);
		p.setFont(font());

		for (int i = 0; i <= 5; i++)
		{
			double f = i / 5;
			int x = pr.left() + static_cast<int>(f * pr.width());
			int y = pr.bottom() + static_cast<int>(f * pr.height());
			p.setPen(QPen(QColor(232, 236, 242), 1, Qt::DashLine));
			p.drawLine(x, pr.top(), x, pr.bottom());
			p.drawLine(pr.left(), y, pr.right(), y);
			p.setPen(QColor(70, 80, 95));
			p.drawText(QRect(x - 30, pr.bottom() + 6, 60, 18), Qt::AlignCenter, QString::number(minX + f * (maxX - minX), 'g', 3));
			p.drawText(QRect(6, y - 9, pr.left() - 12, 18), Qt::AlignCenter | Qt::AlignCenter, QString::number(minY + f * (maxY - minY), 'g', 4));
		}

		p.setPen(QPen(QColor(80, 90, 105), 1.5));
		p.drawRect(pr);
		p.drawText(QRect(pr.left(), height() - 24, pr.width(), 20), Qt::AlignCenter, m_data.xLabel);
		p.save();
		p.translate(18, pr.center().y());
		p.rotate(-90);
		p.drawText(QRect(-120, -10, 240, 20), Qt::AlignCenter, m_data.yLabel);
		p.restore();

		static const QColor pal[3] = {
			QColor(24,110,225),
			QColor(225,65,45),
			QColor(35,165,85)
		};

		for (int si = 0; si < m_data.series; si++)
		{
			const auto& s = m_data.series[si];
			QPainterPath path;
			for (int i = 0; i < s.x.size(); i++)
			{
				QPoint pt(pr.left() + (s.x[i] - minX) / (maxX - minX) * pr.width(),
					pr.bottom() - (s.y[i] - minY / (maxY - minY) * pr.height()));
				if (i == 0)
				{
					path.moveTo(pt);
				}
				else
				{
					path.lineTo(pt);
				}
			}
			p.setPen(QPen(pal[si % 3], 2.2));
			p.drawPath(path);
		}
	}
}