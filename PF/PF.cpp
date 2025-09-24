// LED.cpp (Source file)
#include "PF.h"

PF::PF(int num_p,float p_noise,float m_noise) {
    _num_p=num_p;
    _p_noise=p_noise;
    _m_noise=m_noise;
    _weight = new float[_num_p];
    _particles = new float[_num_p];
    for (int i=0;i<_num_p;i++){
      _weight[i]=1.0/_num_p;
      _particles[i]=0.0;
    }


}

float PF::predict(float input) {
    float val; 
    for (int i=0;i<_num_p;i++){
      int sine=random(2);
      
      if(sine==1){
        val=input+_p_noise*((float)random(100)/100.0);
      }else{
        val=input-_p_noise*((float)random(100)/100.0);
      }
      
      _particles[i]=val;
    }
   

    update_w(input);
    resample();
    return estimate();
}



void PF::update_w(float input){
    float pdf=0.0;
    float num_w=0.0;
    for (int i=0;i<_num_p;i++){
      if(_m_noise>0){

          float val=((input-_particles[i])/(_m_noise));
          pdf=(1.0/(_m_noise*sqrt(3.14*2.0)))*exp(-0.5*val*val);

      }else{
          pdf=0.0;
      }
      _weight[i]=_weight[i]*pdf;
      num_w+=_weight[i];
    }
    if(num_w>0.001){
       for (int i=0;i<_num_p;i++){
          _weight[i]=_weight[i]/num_w;
       
       }

    } else{
     for (int i=0;i<_num_p;i++){
          _weight[i]=1/num_w;
       
       }
    }
}

void PF::resample() {
  
  for(int a=0;a<_num_p;a++){
    int index=random(_num_p);
    _particles[a]=_particles[index];
    _weight[a]=_weight[index];
  }
  


}
float PF::estimate(){




  float sum_p=0.0;
  float sum_w=0.0;
  for(int a=0;a<_num_p;a++){

    sum_p+=_particles[a]*_weight[a];
    sum_w+=_weight[a];
  }
  _output=sum_p/sum_w;
   return sum_p/sum_w;

}
