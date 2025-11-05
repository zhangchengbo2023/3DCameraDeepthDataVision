#include "chartplotter.h"


ChartPlotter::ChartPlotter(QWidget *parent)
    :QWidget(parent)
{
    m_customPlot = new QCustomPlot(this);

    QVBoxLayout* layout = new QVBoxLayout(parent);
    layout->addWidget(m_customPlot);
    layout->setContentsMargins(0,0,0,0);
    //缩放
    //m_customPlot->setInteractions(QCP::iRangeDrag /*| QCP::iRangeZoom*/);
    m_customPlot->setBackground(QBrush(Qt::black));
    QCPGraph * graph = m_customPlot->addGraph();
    graph->setPen(QPen(Qt::red,3));

//    m_customPlot->xAxis->setBasePen(QPen(Qt::white));
//    m_customPlot->yAxis->setBasePen(QPen(Qt::white));
//    m_customPlot->xAxis->setTickPen(QPen(Qt::white));
//    m_customPlot->yAxis->setTickPen(QPen(Qt::white));
//    m_customPlot->xAxis->setSubTickPen(QPen(Qt::white));
//    m_customPlot->yAxis->setSubTickPen(QPen(Qt::white));
    //m_customPlot->xAxis->setTickLabelColor(Qt::white);
    //m_customPlot->xAxis->setVisible(false);//X不可见
    m_customPlot->xAxis->setTickLabels(false);
    m_customPlot->yAxis->setTickLabelColor(Qt::white);
    m_customPlot->xAxis->setRange(0,1500);
    m_customPlot->yAxis->setRange(0,60);
    //m_customPlot->xAxis->setRangeReversed(false);
    m_customPlot->yAxis->setRangeReversed(false);
    //m_customPlot->xAxis->grid()->setVisible(false);
    //m_customPlot->yAxis->grid()->setVisible(false);
    //m_customPlot->xAxis->setLabel("width");
    //m_customPlot->yAxis->setLabel("depth");
    baseLine = new QCPItemLine(m_customPlot);//基准线
    m_dataPoints.clear();
}

ChartPlotter::~ChartPlotter()
{
    //delete  m_customPlot;
}

void ChartPlotter::setData(const QVector<double> &xData, const QVector<double> &yData)
{
    if(xData.size() != yData.size()){
        return;
    }

    //m_customPlot->clearGraphs();

    m_customPlot->graph(0)->setData(xData,yData);

    //m_customPlot->rescaleAxes();

    m_customPlot->replot();
}

void ChartPlotter::clear()
{
    m_customPlot->clearGraphs();
    m_customPlot->replot();
}

void ChartPlotter::setPlotRange(int rangeY)
{
    m_customPlot->yAxis->setRange(0,rangeY);
}

void ChartPlotter::setBaseLine(int height)
{

    baseLine->start->setCoords(m_customPlot->xAxis->range().lower,height);
    baseLine->end->setCoords(m_customPlot->xAxis->range().upper,height);
    baseLine->setPen(QPen(Qt::green,3,Qt::SolidLine));
    m_customPlot->replot();
}

void ChartPlotter::onRangeChanged(int range)
{
    if(range > 100){
        m_customPlot->yAxis->setRange(0,600);
    }else{
        m_customPlot->yAxis->setRange(0,60);
    }
}

void ChartPlotter::addData(double heightValue)
{
    if(m_dataPoints.size() < MAX_DATA_X){
        m_dataPoints.append(heightValue);
    }else{
        m_dataPoints.removeFirst();
        m_dataPoints.append(heightValue);
    }

    QVector<double> x(m_dataPoints.size());
    for (int i = 0;i < m_dataPoints.size(); ++i) {
        x[i] = i;
    }
    m_customPlot->graph(0)->setData(x,m_dataPoints);

    m_customPlot->replot(QCustomPlot::rpQueuedReplot);
}
