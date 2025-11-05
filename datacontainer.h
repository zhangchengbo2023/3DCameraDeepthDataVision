#ifndef DATACONTAINER_H
#define DATACONTAINER_H
#include <QVector>
#include <limits>
#include <numeric>
class DataContainer
{

private:
    QVector<double> m_data;
    double m_minVal;
    double m_maxVal;
    double m_sum;
    bool m_isEmpty;

public:
    DataContainer()
        :m_minVal(0),m_maxVal(0),m_sum(0),m_isEmpty(true)
    {

    }

    void append(double val) {
        m_data.append(val);

        if(m_isEmpty){
            m_minVal = val;
            m_maxVal = val;
            m_sum = val;
            m_isEmpty = false;
        }else{
            if(val < m_minVal){
                m_minVal = val;
            }
            if(val > m_maxVal){
                m_maxVal = val;
            }

            m_sum += val;
        }
    }

    void append(const QVector<double>& values){
        if(values.isEmpty()) return;
        if(m_isEmpty){

            m_minVal = *std::min_element(values.begin(),values.end());
            m_maxVal = *std::max_element(values.begin(),values.end());
            m_sum = std::accumulate(values.begin(), values.end(), 0.0);
            m_isEmpty = false;
        }else{
            for(double value : values){
                if(value < m_minVal) m_minVal = value;
                if(value > m_maxVal) m_maxVal = value;
                m_sum += value;
            }
        }
        m_data.append(values);
    }

    double minValue()const {
        if(m_isEmpty){
            return std::numeric_limits<double>::quiet_NaN();
        }
        return  m_minVal;
    }

    double maxValue()const {
        if(m_isEmpty){
            return std::numeric_limits<double>::quiet_NaN();
        }
        return  m_maxVal;
    }

    double averageVaule()const {
        if (m_isEmpty) return std::numeric_limits<double>::quiet_NaN();
                return m_sum / m_data.size();
    }
    void clear(){
        m_data.clear();
        m_isEmpty = true;
        m_minVal = 0;
        m_maxVal = 0;
        m_sum = 0;
    }

    bool isEmpty()const {
        return m_isEmpty;
    }
};

#endif // DATACONTAINER_H
