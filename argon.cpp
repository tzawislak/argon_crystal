
#include "argon.h"


int main(){
  static std::random_device rd;
  static std::mt19937 gen(rd());

  FILE* r_output = fopen(r_output_path.c_str(), "w");
  FILE* p_output = fopen(p_output_path.c_str(), "w");


  int n=55;
  int N = n*n*n;
  double a=0.38;
  double k=1.;
  double T0=1.;
  double m=1.;

  double r[N][3];
  double p[N][3];

  double p_CM[3] = {0., 0., 0.}; // CENTER OF MASS MOMENTUM

  for(int i0=0; i0<n; ++i0){
    for(int i1=0; i1<n; ++i1){
      for(int i2=0; i2<n; ++i2){
        // COORDINATES
        int i = i0 + n*i1 + n*n*i2; // ITERATOR THROUGH ALL PARTIICLES

        r[i][0] = a/2. * (2.*i0 + i1 + i2 - 2.*n + 2.);
        r[i][1] = a*sqrt(3)/2. * (i1 - n/2. + 0.5) + a*sqrt(3)/6. * (i2 - 0.5*n + 0.5);
        r[i][2] = a*sqrt(2./3.) * (i2 - 0.5*n + 0.5);
        fprintf(r_output, "%lf\t%lf\t%lf\n", r[i][0], r[i][1], r[i][2]);

        // MOMENTA
        std::uniform_real_distribution<double> dis(0.0,1.0);
        for (int I3 = 0; I3 < 3; ++I3) p[i][I3] = sqrt( -1* m * k *T0 * log( dis(gen) ) );
        // SIGN OF PARTICULAR MOMENTUM COORDINATES
        for (int I3 = 0; I3 < 3; ++I3) p[i][I3] *= ( dis(gen) < 0.5 ) ? -1 : 1;
        // CALCULATE CENTER OF MASS MOMENTUM
        for (int I3 = 0; I3 < 3; ++I3) p_CM[I3] += p[i][I3];
      }
    }
  }

  // SHIFT ALL MOMENTUM COORDINATES TO ENSURE CENTER OF MASS BEING AT REST
  // AND PRINT THE RESULTS
  for(int i=0; i<N; ++i){
    for (int I3 = 0; I3 < 3; ++I3)  p[i][I3] -= p_CM[I3] / N;
    fprintf(r_output, "%lf\t%lf\t%lf\n", r[i][0], r[i][1], r[i][2]);
    fprintf(p_output, "%lf\t%lf\t%lf\n", p[i][0], p[i][1], p[i][2]);
  }


  fclose(r_output);
  fclose(p_output);

  return 0;
}
