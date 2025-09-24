// PF.h (Header file)


#ifndef PF_H
#define PF_H
#include <Arduino.h>


class PF {
 public:


    PF(int num_p,float p_noise,float m_noise); // Constructor
    
    
    float predict(float input);
    void update_w(float input);
    void resample();
    float estimate();
    
 private:
    int _num_p;
    float _p_noise;
    float _m_noise;
    float* _particles;
    float* _weight;
    float _output;


};

#endif
