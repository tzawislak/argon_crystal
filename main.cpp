#include "argon.h"


int main(){

  Parameters pars;
  State st( pars.N );

  SetInitialCoordAndMomenta( pars, st);

  OneIteration(pars, st);

  st.printCoordinates();
  st.printMomenta();
  st.printForces();

  printf(" V = %lf\n P = %lf\n", st.V, st.P );


  return 0;
}
















//
