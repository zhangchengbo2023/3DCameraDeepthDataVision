#ifndef CHARTPLOTTER_H
#define CHARTPLOTTER_H
#include <QObject>
#include <QWidget>
#include "qcustomplot.h"
const int MAX_DATA_X = 1000;
class ChartPlotter : public QWidget
{
    Q_OBJECT
public:
    explicit ChartPlotter(QWidget* parent = nullptr);
    ~ ChartPlotter();
    void setData(const QVector<double>& xData,const QVector<double>& yData);
    void addData(double heightValue);
    void clear();
    void setPlotRange(int rangeY);
public slots:
    void setBaseLine(int height);
    void onRangeChanged(int range);
private:
    QCustomPlot* m_customPlot;
    QCPItemLine* baseLine;
    QVector<double> m_dataPoints;
};

#endif // CHARTPLOTTER_H
