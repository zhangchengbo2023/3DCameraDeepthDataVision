#ifndef CAMERAWORKER_H
#define CAMERAWORKER_H
#pragma once
#include <Windows.h>
#include "vision_sdk.h"
#include <QObject>
#include <QtGlobal>
#include <algorithm>
#include <QImage>
#include "opencv2/opencv.hpp"
#include <QThread>
#include "datacontainer.h"


class CameraWorker : public QObject
{
    Q_OBJECT
public:


    static CameraWorker* instance();
    void savePCLD(vision_dev_t *dev,vision_depth_map_t* profile_map);//保存点云
    void save_profile_image(vision_dev_t *dev,vision_depth_map_t* profile_map);//保存深度图 亮度图
    QImage depthMapToQImage(vision_depth_map_t* depthMap);//图片转换
    QImage cvMatToQImage(const cv::Mat &mat);
    void renderImg();
signals:
    //void grabFinished(cv::Mat depth,cv::Mat intensity);
    void logMessage(const QString &msg);
    void grabFinished();
    void grabRestart();
    void dataReady(const QVector<double>& data_x,const QVector<double>& data_y);
    void pointData(double max,double min,double average);
    void avgData(double value);
    void send3Average(double val1,double val2,double val3);
    void avgData3Unit(double val1,double val2,double val3);
    void minMaxData3Unit(double min1,double max1,double min2,double max2,double min3,double max3);
    void RGBImage(QImage& img);
public slots:
    bool initSdk(const QString& logPath = "./LOG");
    bool uninitSdk();
    bool connectDevice(/*const QString& ip, int deviceType = -1*/);
    bool connectDeviceBySwitchMode(bool rgb);//切换模式 重新申请缓冲区数据

    bool startGrabbing();
    void stopGrabbing();

    void on_grab_finished();
    void grabTimerStart();
    void grabTimerStop();
    void testGrab();//单次触发

    void get3Average();

private:
    explicit CameraWorker(QObject *parent = nullptr);
    ~CameraWorker();
    static int frameCallback(vision_dev_t *dev, void *frame, void *data, int lines); // 静态回调
    static int frameCallbackRGB(vision_dev_t *dev, void *frame, void *data, int lines); //彩色图回调
    void emitGrabFinished(){
        emit grabFinished();
    }
    int handleFrame(vision_depth_map_t *profile_map);
    int handleFrameRGB(vision_depth_map_t *profile_map);
    void processZDepth(void* data,int width,int heigh,float x_scale = 1.0f,float z_scale = 1.0f);
    vision_dev_t *m_device = nullptr;
    vision_buf_t *buf = nullptr;
    bool m_initialized = false;
    int grab_flag = 0;

    int m_dataMode = 5;
    int m_hsMode = 0;
    std::atomic_bool m_running;
    QTimer *timer;
    unsigned short* copiedData;
    QVector<double> data_x,data_y;
    DataContainer container1;
    DataContainer container2;
    DataContainer container3;
    DataContainer countforContainer1;
    DataContainer countforContainer2;
    DataContainer countforContainer3;
    DataContainer table1;
    DataContainer table2;
    DataContainer table3;
    QTimer* timerRefresh;

};

#endif // CAMERAWORKER_H
