#pragma once
#include <QColor>
#include <algorithm>
#include <cmath>

class ColorMap {
public:
	static QColor mapValue(double val, double minVal, double maxVal, bool inverted = false)
	{
		if (!std::isfinite(val))
		{
			return QColor(175, 180, 188);
		}
		double t = (maxVal > minVal + 1e-12) ? (val - minVal) / (maxVal - minVal) : 0.5;
		//t = std::clamp(t, 0.0, 1.0);
		t = std::min(std::max(t, 0.0), 1.0);
		if (inverted)
			t = 1.0 - t;

		struct Stop { double pos; int r, g, b; };
		static constexpr Stop stops[5] = {
			{0.00,   0,  48, 245},
			{0.25,   0, 210, 235},
			{0.50,  32, 210,  55},
			{0.75, 250, 215,   0},
			{1.00, 235,  30,  20}
		};
		for (int i = 0; i < 4; i++)
		{
			if (t <= stops[i + 1].pos) {
				double local = (t - stops[i].pos) / (stops[i + 1].pos - stops[i].pos);
				int r = static_cast<int>(stops[i].r + local * (stops[i + 1].r - stops[i].r));
				int g = static_cast<int>(stops[i].g + local * (stops[i + 1].g - stops[i].g));
				int b = static_cast<int>(stops[i].b + local * (stops[i + 1].b - stops[i].b));
				return QColor(r, g, b);
			}
		}
		return QColor(235, 30, 20);
	}
};