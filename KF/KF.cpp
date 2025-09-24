#include "Kf.h"

KF::KF(float s, float kk, float f,float q,float r, float h){

 _s=s;
 _kk=kk;
 _f=f;
 _q=q;
 _r=r;
 _h=h;

}
void KF::KF_update(float res,float pk){
 _res=res;
 _pk=pk;

} 
float KF::get_res(){
   return _res;
}
float KF::get_pk(){
   return _pk;
}
float KF::KF_predict(float z){
    

    _pk = _f * _pk * _f + _q;
    _s = _r + _h * _pk * _h;
    _kk = (_pk * _h) / _s;
    _pk = (1 - _kk * _h) * _pk;
    _res = _f * _res + _kk * (z - _h * _f * _res);
    return _res;

}