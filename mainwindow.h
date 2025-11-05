#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "cameraworker.h"
#include <QThread>
#include "chartplotter.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void initUiLogger(MainWindow* window);
    void clearTable();
private slots:

    void updataPlot(const QVector<double>& x_data,const QVector<double>& y_data);
    void replotData(double heightValue);
    void replot3Data(double val1,double val2,double val3);
    void tableData(double max,double min,double avg);
    void table3Data(double min1,double max1,double min2,double max2,double min3,double max3);
    void update3average(double avg1,double avg2,double avg3);
    void logforUI(const QString& message);


    void displayRGB(QImage& img);
    void on_pushButton_init_clicked();

    void on_pushButton_deinit_clicked();

    void on_pushButton_connectDev_clicked();

    void on_pushButton_startgrab_clicked();

    void on_pushButton_stopgrab_clicked();

    void on_pushButton_init_2_clicked();



    void on_pushButton_baseLine_clicked();

    void on_pushButton_baseLine_3_clicked();

    void on_radioButton_clicked();
    void on_pushButton_baseLine_2_clicked();

signals:
    void rgbModeOn(bool val);
private:
    Ui::MainWindow *ui;
    CameraWorker* camera;
    QThread* workerThread = nullptr;
    ChartPlotter* plotter = nullptr;
    ChartPlotter* plotter2 = nullptr;
    ChartPlotter* plotter3 = nullptr;
    int m_currentRow = 0;//显示当前行
    bool rgbFlag = true;
};
#endif // MAINWINDOW_H
