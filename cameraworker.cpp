#include "cameraworker.h"
#include <QDebug>
#include "QsLog/QsLog.h"
#include <QTimer>
#include"vision_depth/include/vision_depth.h"
#include <QFileDialog>
#include <QCoreApplication>
static CameraWorker* s_instance = nullptr;
static int m_grabLines = 1;
static int m_grab_line_count = 0;
static bool isRgbMode = true;
static vision_depth_map_t *cb_depth_map = nullptr;
CameraWorker::CameraWorker(QObject *parent)
    :QObject(parent),m_running(false),timer(new QTimer(this))
{
    s_instance = this;
    //单行数据为  height:1  width:1868 一次性获取数据空间
    copiedData = new unsigned short[1900];
    //data_x.reserve(1900);
    //data_x.reserve(1900);
    connect(this,&CameraWorker::grabFinished,this,&CameraWorker::on_grab_finished,Qt::BlockingQueuedConnection);
    connect(this,&CameraWorker::grabRestart,this,&CameraWorker::startGrabbing);

    timer->setInterval(3000);
    connect(timer,&QTimer::timeout,this,&CameraWorker::startGrabbing);
    initSdk();

    timerRefresh = new QTimer(this);
    timerRefresh->setInterval(1000 * 60 * 5);
    connect(timerRefresh,&QTimer::timeout,this,&CameraWorker::get3Average);

}

CameraWorker::~CameraWorker()
{
    stopGrabbing();
    delete [] copiedData;
    if(m_device){

        vision_free_buf(buf);
        vision_disconnect_dev(m_device);
        vision_destroy_dev(m_device);
        m_device = nullptr;
        s_instance = nullptr;
        vision_deinit_sdk();
    }
}

CameraWorker *CameraWorker::instance()
{
    static CameraWorker instance;
    return &instance;
}

bool CameraWorker::initSdk(const QString &logPath)
{
    //QLOG_DEBUG()<<"initSdk at thread:"<<QThread::currentThreadId();
    if(vision_init_sdk(nullptr,logPath.toStdString().c_str()) == 0){
        m_initialized = true;
        QLOG_DEBUG()<<"sdk init succeed";
        connectDevice();
        return true;

    }
    QLOG_DEBUG()<<"sdk init failed";
    return false;


}

bool CameraWorker::uninitSdk()
{
    //QLOG_DEBUG()<<"uninitSdk at thread:"<<QThread::currentThreadId();
    //vision_deinit_sdk();
    //return true;

    double min,max,avg;
    min = 2.80;
    max = 3.97;
    avg = 3.05;
    emit pointData(max,min,avg);
    return true;
}

bool CameraWorker::connectDevice(/*const QString &ip, int deviceType*/)
{


    if(!m_initialized) return false;
    //创建设备
    m_device = vision_create_dev(const_cast<char*>("192.168.1.3"),5);
    if(!m_device){
        QLOG_DEBUG()<<"vision_create_dev failed";
        return false;
    }


    //连接设备
    int ret = vision_connect_dev(m_device);
    if(ret != 0){
        QLOG_DEBUG()<<"vision_connect_dev failed,err code:"<<m_device->error_code;
        return false;
    }else if(ret == DEV_PARAM_DO_NOT_MATCH){
        QLOG_DEBUG()<<"Firmware vision is not correct";
        return false;
    }else{
        QLOG_DEBUG()<<"vision_connect_dev succeed";
    }


   //申请缓冲区
   buf = vision_alloc_depth_map_buf(m_device,m_dataMode,0,m_grabLines,2);
   //绑定缓冲区
   ret = vision_bind_buf(m_device,buf);
   if(ret != 0){
       QLOG_DEBUG()<<"vision_bind_buf failed";
       return false;
   }
   //设置采集方式 注册回调
   ret = vision_enable_async_mode(m_device,1,CameraWorker::frameCallback);
   if(ret != 0){
       QLOG_DEBUG()<<"vision_enable_async_mode failed";
       return false;
   }
   return true;
}

bool CameraWorker::connectDeviceBySwitchMode(bool rgb)
{

    if(rgb){
        //彩图模式
        isRgbMode = true;
        m_grabLines = 680;
    }else{
        isRgbMode = false;
        //轮廓图模式  取单行
        m_grabLines = 1;
    }
    QLOG_DEBUG()<<"rgB mode switch:"<<isRgbMode;
   //释放原来缓冲区 重新申请 重新绑定
   vision_free_buf(buf);
   //申请缓冲区
   buf = vision_alloc_depth_map_buf(m_device,m_dataMode,0,m_grabLines,2);
   //绑定缓冲区
   int ret = vision_bind_buf(m_device,buf);
   if(ret != 0){
       QLOG_DEBUG()<<"vision_bind_buf failed";
       return false;
   }
   //设置采集方式 注册回调
   if(rgb){

       ret = vision_enable_async_mode(m_device,1,CameraWorker::frameCallbackRGB);
       if(ret != 0){
           QLOG_DEBUG()<<"vision_enable_async_mode failed";
           return false;
       }
   }else{
       ret = vision_enable_async_mode(m_device,1,CameraWorker::frameCallback);
       if(ret != 0){
           QLOG_DEBUG()<<"vision_enable_async_mode failed";
           return false;
       }
   }

   return true;
}

bool CameraWorker::startGrabbing()
{


    if(!m_device) return false;

    int ret = vision_trigger_en_ctrl(m_device,true);
    if (ret != 0){
        QLOG_DEBUG()<<"trigger start failed,err code:"<<ret;
        return false;
    }

    return true;


}

void CameraWorker::stopGrabbing()
{
//    m_running = false;
//    if(m_device){
//        //vision_grab_stop(m_device);
//        if(grab_flag){
//            vision_trigger_en_ctrl(m_device,false);
//        }
//        //vision_trigger_en_ctrl(m_device,false);
//    }

    vision_trigger_en_ctrl(m_device,false);
}

void CameraWorker::on_grab_finished()
{
    //QLOG_DEBUG()<<"on grab finished...";
    m_grab_line_count = 0;
    int ret = vision_trigger_en_ctrl(m_device, false);
    if (ret != 0)
    {
          QLOG_DEBUG()<<"vision_trigger_en_ctrl failed";
    }

    //当前帧处理
    instance()->handleFrame(cb_depth_map);




//    QThread::sleep(200);
//    //开启采集下一帧
//    vision_trigger_en_ctrl(m_device,true);//再次开启采集

}

void CameraWorker::grabTimerStart()
{
    timer->stop();
    timer->setSingleShot(false);
    timer->start();

    //开始采集 开始计时  5秒钟计算一次数据
    timerRefresh->start();

}

void CameraWorker::grabTimerStop()
{
    timer->stop();
    timerRefresh->stop();
}

void CameraWorker::testGrab()
{

    timer->stop();
    timer->setSingleShot(true);
    timer->start();
}

void CameraWorker::get3Average()
{

    double avg1 = countforContainer1.averageVaule();
    double avg2 = countforContainer2.averageVaule();
    double avg3 = countforContainer3.averageVaule();
    countforContainer1.clear();
    countforContainer2.clear();
    countforContainer3.clear();
    emit send3Average(avg1,avg2,avg3);
    QLOG_DEBUG()<<"update average.0-400:"<<avg1<<",400-800:"<<avg2<<",800-1200:"<<avg3;
}



QImage CameraWorker::cvMatToQImage(const cv::Mat &mat)
{
    switch(mat.type()) {
           // 8位 4通道
           case CV_8UC4: {
               QImage image(mat.data, mat.cols, mat.rows,
                           static_cast<int>(mat.step),
                           QImage::Format_ARGB32);
               return image.copy();
           }
           // 8位 3通道
           case CV_8UC3: {
               QImage image(mat.data, mat.cols, mat.rows,
                           static_cast<int>(mat.step),
                           QImage::Format_RGB888);
               return image.rgbSwapped().copy();  // OpenCV是BGR，Qt需要RGB
           }
           // 8位 1通道
           case CV_8UC1: {
               QImage image(mat.data, mat.cols, mat.rows,
                           static_cast<int>(mat.step),
                           QImage::Format_Grayscale8);
               return image.copy();
           }
           default:
               qWarning() << "Unsupported cv::Mat type:" << mat.type();
               return QImage();
       }
}


void CameraWorker::savePCLD(vision_dev_t *dev, vision_depth_map_t *profile_map)
{
    //QLOG_DEBUG()<<"saving PCLD...";
    vision_point_cloud_t pc;
    pc.p = (vision_point_t*)malloc(profile_map->head.width * profile_map->head.height * sizeof(vision_point_t));
    if(CORRECT == vision_convert_depth_map_to_pcld(profile_map,&pc,profile_map->head.width*profile_map->head.height)){
        pc.head.width = profile_map->head.width;
        pc.head.height = profile_map->head.height;

        //save
        if(CORRECT == vision_save_pcld(dev,"pcld.pcd",&pc)){

            //QLOG_DEBUG()<<"vision_save_pcld succedd";
        }
    }
}

void CameraWorker::save_profile_image(vision_dev_t *dev, vision_depth_map_t *profile_map)
{
    //QLOG_DEBUG()<<"saving profile_image...";
    int ret = vision_save_depth_map(dev,"profile_depth.png",profile_map);
    if(ret != 0){
        QLOG_DEBUG()<<"saving profile_image failed";
    }


    //render
    cv::Mat depthImg = cv::imread("profile_depth.png",cv::IMREAD_UNCHANGED);

        cv::Mat rgbImg;
        bool autoCalculation = true;
        int min = 0;
        int max = 65535;
        if(vision_depth_rendering(depthImg,rgbImg,autoCalculation,min,max)){
            //cv::imwrite("renderImg.png",rgbImg);
            //cv::waitKey(0);

            QImage qrgbImg = cvMatToQImage(rgbImg);
            emit RGBImage(qrgbImg);

        }else{
            QLOG_DEBUG()<<"render failed";
        }

//    if((profile_map->intensity_img) && (profile_map->intensity_img->data)){
//        ret = vision_save_img("profile_intensity.png",profile_map->intensity_img->data,profile_map->intensity_img->head.width,profile_map->intensity_img->head.height,VISION_IMAGE_FORMAT_16BIT_USHORT);
//        //QString msg = QString("profile intensity map grab fid %1,sid %2").arg(profile_map->intensity_img->head.fid).arg(profile_map->intensity_img->head.sid);
//         QLOG_DEBUG()<<"profile intensity map grab fid:"<<profile_map->intensity_img->head.fid<<",sid:"<<profile_map->intensity_img->head.sid;
//    }

}

QImage CameraWorker::depthMapToQImage(vision_depth_map_t *depthMap)
{
    if (!depthMap || !depthMap->data) {
            return QImage(); // 返回空图像
        }

        int width = depthMap->head.width;
        int height = depthMap->head.height;
        uint16_t* rawData = reinterpret_cast<uint16_t*>(depthMap->data);

        // 找最大/最小值用于归一化
        uint16_t minValue = std::numeric_limits<uint16_t>::max();
        uint16_t maxValue = 0;
        for (int i = 0; i < width * height; ++i) {
            uint16_t val = rawData[i];
            if (val > 0) { // 排除无效点（如 0 表示无深度）
                minValue = std::min(minValue, val);
                maxValue = std::max(maxValue, val);
            }
        }

        if (minValue >= maxValue) {
            return QImage(width, height, QImage::Format_Grayscale8); // 避免除以 0
        }

        QImage image(width, height, QImage::Format_Grayscale8);
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                int index = y * width + x;
                uint16_t value = rawData[index];

                uchar gray = 0;
                if (value > 0) {
                    gray = static_cast<uchar>(255.0 * (value - minValue) / (maxValue - minValue));
                }

                image.setPixel(x, y, qRgb(gray, gray, gray));
            }
        }

        return image;
}



void CameraWorker::renderImg()
{
    cv::Mat depthImg = cv::imread("renderImg.png",cv::IMREAD_UNCHANGED);
    QImage rgb = cvMatToQImage(depthImg);
    emit RGBImage(rgb);

}

int CameraWorker::frameCallback(vision_dev_t *dev, void *frame, void *data, int lines)
{

    //高速模式  单行深度图
    m_grab_line_count += lines;
    if(m_grab_line_count == m_grabLines){
        vision_depth_map_t* depth_map = static_cast<vision_depth_map_t*>(frame);
        cb_depth_map = depth_map;
        //QLOG_DEBUG()<<"get line count:"<<m_grab_line_count;
        instance()->emitGrabFinished();//标记采集完成


        }
    return 0;
}

int CameraWorker::frameCallbackRGB(vision_dev_t *dev, void *frame, void *data, int lines)
{
    //多行深度图
    if(!s_instance) return 0;
    vision_depth_map_t* profile_map = static_cast<vision_depth_map_t*>(frame);
    if(profile_map && !(profile_map->head.flags & FRAME_EOF && profile_map->head.height == 0)){
    s_instance->handleFrameRGB(profile_map);
    //instance()->emitGrabFinished();//标记采集完成
    }
    return 0;
}



int CameraWorker::handleFrame(vision_depth_map_t *profile_map)
{
    //单行深度图 绘制轮廓
    processZDepth(profile_map->data,profile_map->head.width,profile_map->head.height,profile_map->param->x_scale,profile_map->param->z_scale);

    return 0;
}

int CameraWorker::handleFrameRGB(vision_depth_map_t *profile_map)
{
    //多行深度图 存储 渲染彩色图
    save_profile_image(m_device,profile_map);
    return 0;
}

void CameraWorker::processZDepth(void *data, int width, int heigh, float x_scale,float z_scale)
{

    //height:1   width:1868

    //QLOG_DEBUG()<<"process point data,width="<<width<<",height="<<heigh;

    container1.clear();//0-400
    container2.clear();//400-800
    container3.clear();//800-1200
    //data_x.clear();
    //data_y.clear();
    int totalPixels = width * heigh;

    //unsigned short* copiedData = new unsigned short[totalPixels];
    std::memcpy(copiedData,data,totalPixels * sizeof(unsigned short));

    for(int i = 0;i < width; ++i){
        for(int j = 0; j < heigh; ++j){
            int index = j * width + i;
            unsigned short depth_val = copiedData[index];

            //深度为0 跳过
            if(depth_val == 0) continue;

            float X = x_scale * i;
            float Z = z_scale * depth_val;
            if (X < 400){
                container1.append(Z);
            }else if((400 < X) && (X < 800)){
                container2.append(Z);
            }else{
                container3.append(Z);
            }

            //data_x.append(X);
            //data_y.append(Z);
        }


    }
    //emit dataReady(data_x,data_y);



    //    container.append(data_y);
    //    //获取最大最小值 平均值
    //    double min,max,average;
    //    min = container.minValue();
    //    max = container.maxValue();
    //    average = container.averageVaule();
    //    emit pointData(max,min,average);


    //平均值
    double avg1 = container1.averageVaule();
    double avg2 = container2.averageVaule();
    double avg3 = container3.averageVaule();
    emit avgData3Unit(avg1,avg2,avg3);



    //记录当前平均值
    countforContainer1.append(avg1);
    countforContainer2.append(avg2);
    countforContainer3.append(avg3);

//    table1.append(avg1);
//    table2.append(avg2);
//    table3.append(avg3);


    //emit minMaxData3Unit(table1.minValue(),table1.maxValue(),table2.minValue(),table2.maxValue(),table3.minValue(),table3.maxValue());
}
