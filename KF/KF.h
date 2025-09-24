// PF.h (Header file)


#ifndef KF_H
#define KF_H
#include <Arduino.h>


class KF {
 public:


    KF(float s, float kk, float f,float q,float r, float h);
    void KF_update(float res,float pk);
    float KF_predict(float z);
    float get_res();
    float get_pk();
 private:
    float _s = 0.0;
    float _kk = 0.0;
    float _f = 1.0;
    float _q = 0.5;
    float _r = 0.1;
    float _h = 1.0;
    float _res=0.0;
    float _pk=0.0;
    float _z=0.0;


};

#endif