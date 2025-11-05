#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "QsLog/QsLog.h"
#include <QTableWidgetItem>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->label_3->setVisible(false);
    ui->lineEdit_3->setVisible(false);
    ui->pushButton_connectDev->setVisible(false);
    ui->pushButton_init_2->setVisible(false);
    ui->label_rgbImg->setVisible(false);
    ui->radioButton->setVisible(false);
//    ui->tableWidget->resizeColumnsToContents();
//    ui->tableWidget->resizeRowsToContents();
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget_3->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
//    ui->tableWidget->setStyleSheet("QTableWidget::item { padding: 10px; }");
//    ui->tableWidget_2->setStyleSheet("QTableWidget::item { padding: 10px; }");
//    ui->tableWidget_3->setStyleSheet("QTableWidget::item { padding: 10px; }");
    initUiLogger(this);

    camera = CameraWorker::instance();
    workerThread = new QThread;
    camera->moveToThread(workerThread);


    workerThread->start();



    plotter = new ChartPlotter(ui->widget_curveData1);
    plotter2 = new ChartPlotter(ui->widget_curveData_2);
    plotter3 = new ChartPlotter(ui->widget_curveData_3);
    plotter->setBaseLine(30);
    plotter2->setBaseLine(30);
    plotter3->setBaseLine(30);
    connect(camera,&CameraWorker::dataReady,this,&MainWindow::updataPlot);
    connect(camera,&CameraWorker::pointData,this,&MainWindow::tableData);
    connect(camera,&CameraWorker::avgData,this,&MainWindow::replotData);
    connect(camera,&CameraWorker::avgData3Unit,this,&MainWindow::replot3Data);
    //connect(camera,&CameraWorker::minMaxData3Unit,this,&MainWindow::table3Data);
    connect(camera,&CameraWorker::send3Average,this,&MainWindow::update3average);
    connect(camera,&CameraWorker::RGBImage,this,&MainWindow::displayRGB);

    //状态切换关联到相机
    connect(this,&MainWindow::rgbModeOn,camera,&CameraWorker::connectDeviceBySwitchMode);


}
void MainWindow::initUiLogger(MainWindow *window)
{
    //init ui logger
    QsLogging::Logger& logger =  QsLogging::Logger::instance();
    logger.setLoggingLevel(QsLogging::DebugLevel);
    QsLogging::DestinationPtr objectDestination(QsLogging::DestinationFactory::MakeFunctorDestination(window,SLOT(logforUI(QString))));
    logger.addDestination(objectDestination);
}

void MainWindow::clearTable()
{
    ui->tableWidget->clearContents();
    m_currentRow = 0;
    QStringList rowHeaders;
            for (int i = 1; i <= 4; ++i) {
                rowHeaders << QString::number(i);
            }
            ui->tableWidget->setVerticalHeaderLabels(rowHeaders);
}

void MainWindow::updataPlot(const QVector<double>& x_data, const QVector<double>& y_data)
{
    //QLOG_DEBUG()<<"update Plot";
    plotter->setData(x_data,y_data);
}

void MainWindow::replotData(double heightValue)
{
    plotter->addData(heightValue);
}

void MainWindow::replot3Data(double val1, double val2, double val3)
{
//    if(val1 > 100){
//        plotter->setPlotRange(600);
//    }
//    if(val2 > 100){
//        plotter2->setPlotRange(600);
//    }
//    if(val3 > 100){
//        plotter3->setPlotRange(600);
//    }
    plotter->addData(val1);
    plotter2->addData(val2);
    plotter3->addData(val3);
}

void MainWindow::tableData(double max, double min, double avg)
{
    if(m_currentRow >= 4){
        clearTable();
    }
    QTableWidgetItem *oldItem = ui->tableWidget->item(m_currentRow,0);
    if(oldItem){
        delete oldItem;
    }
    oldItem = ui->tableWidget->item(m_currentRow,1);
        if(oldItem){
            delete oldItem;
        }
    oldItem = ui->tableWidget->item(m_currentRow,2);
        if(oldItem){
           delete oldItem;
        }
    ui->tableWidget->setItem(m_currentRow,0,new QTableWidgetItem(QString::number(max,'f',2)));
    ui->tableWidget->setItem(m_currentRow,1,new QTableWidgetItem(QString::number(min,'f',2)));
    ui->tableWidget->setItem(m_currentRow,2,new QTableWidgetItem(QString::number(avg,'f',2)));
    m_currentRow++;
    ui->tableWidget->scrollToItem(ui->tableWidget->item(m_currentRow-1, 0));
}

void MainWindow::table3Data(double min1, double max1, double min2, double max2, double min3, double max3)
{

    ui->tableWidget->setItem(0,1,new QTableWidgetItem(QString::number(max1,'f',2)));


    ui->tableWidget_2->setItem(0,0,new QTableWidgetItem(QString::number(min2,'f',2)));
    ui->tableWidget_2->setItem(0,1,new QTableWidgetItem(QString::number(max2,'f',2)));


    ui->tableWidget_3->setItem(0,0,new QTableWidgetItem(QString::number(min3,'f',2)));
    ui->tableWidget_3->setItem(0,1,new QTableWidgetItem(QString::number(max3,'f',2)));

}

void MainWindow::update3average(double avg1, double avg2, double avg3)
{
    ui->tableWidget->setItem(0,0,new QTableWidgetItem(QString::number(avg1,'f',2)));

    ui->tableWidget_2->setItem(0,0,new QTableWidgetItem(QString::number(avg2,'f',2)));

    ui->tableWidget_3->setItem(0,0,new QTableWidgetItem(QString::number(avg3,'f',2)));
}

MainWindow::~MainWindow()
{

    workerThread->quit();
    workerThread->wait();
    delete ui;

    delete workerThread;

}

void MainWindow::logforUI(const QString &message)
{
    ui->textEdit->append(message);
}

void MainWindow::displayRGB(QImage &img)
{
    QPixmap pixmap = QPixmap::fromImage(img);



    QSize labelSize = ui->label_rgbImg->size();
        QSize scaledSize = img.size();
        scaledSize.scale(labelSize, Qt::KeepAspectRatio);

        // 缩放图像
        QPixmap scaledPixmap = pixmap.scaled(scaledSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        ui->label_rgbImg->setPixmap(scaledPixmap);
}


void MainWindow::on_pushButton_init_clicked()
{
    //camera->initSdk();
    QMetaObject::invokeMethod(camera,"initSdk",Qt::QueuedConnection);
}

void MainWindow::on_pushButton_deinit_clicked()
{
    //camera->uninitSdk();
    QMetaObject::invokeMethod(camera,"uninitSdk",Qt::QueuedConnection);
}

void MainWindow::on_pushButton_connectDev_clicked()
{
    //QLOG_DEBUG()<<ui->lineEdit_3->text();
    //camera->connectDevice(ui->lineEdit_3->text());
    QString ip = ui->lineEdit_3->text();
    QMetaObject::invokeMethod(camera,"connectDevice",Qt::QueuedConnection/*,Q_ARG(QString,ip)*/);
}

void MainWindow::on_pushButton_startgrab_clicked()
{
//    //模式切换去使能
//    ui->radioButton->setEnabled(false);

//    //查看当前模式
//    if(rgbFlag){
//        //彩色图模式
//        QMetaObject::invokeMethod(camera,"startGrabbing",Qt::QueuedConnection);
//    }else{
//        //轮廓图模式
//        QMetaObject::invokeMethod(camera,"grabTimerStart",Qt::QueuedConnection);
//    }

    QMetaObject::invokeMethod(camera,"grabTimerStart",Qt::QueuedConnection);
}

void MainWindow::on_pushButton_stopgrab_clicked()
{

//    //模式切换恢复使能
//    ui->radioButton->setEnabled(true);


//    //查看当前模式
//    if(rgbFlag){
//        //彩色图模式
//        QMetaObject::invokeMethod(camera,"stopGrabbing",Qt::QueuedConnection);
//    }else{
//        //轮廓图模式
//        QMetaObject::invokeMethod(camera,"grabTimerStop",Qt::QueuedConnection);
//    }

    QMetaObject::invokeMethod(camera,"grabTimerStop",Qt::QueuedConnection);

}

void MainWindow::on_pushButton_init_2_clicked()
{
    //QMetaObject::invokeMethod(camera,"testGrab",Qt::QueuedConnection);
}



void MainWindow::on_pushButton_baseLine_clicked()
{
    int val = ui->lineEdit->text().toInt();
    QLOG_DEBUG()<<"plotter 1 base line height:"<<val;
    plotter->setBaseLine(val);
}

void MainWindow::on_pushButton_baseLine_3_clicked()
{
    int val = ui->lineEdit->text().toInt();
    QLOG_DEBUG()<<"plotter 3 base line height:"<<val;
    plotter3->setBaseLine(val);
}

void MainWindow::on_radioButton_clicked()
{
    if(ui->radioButton->isChecked()){
        QLOG_DEBUG()<<"rgm is off";
        rgbFlag = false;
        emit rgbModeOn(false);
    }else{
        QLOG_DEBUG()<<"rgb is on";
        rgbFlag = true;
        emit rgbModeOn(true);
    }
}

void MainWindow::on_pushButton_baseLine_2_clicked()
{
    int val = ui->lineEdit->text().toInt();
    QLOG_DEBUG()<<"plotter 2 base line height:"<<val;
    plotter2->setBaseLine(val);
}
