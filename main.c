//-----------------------------------------------------------------------------
/*
   Universidade Federal de Uberlândia
   Faculdade de Engenharia Química

Data: 26/06/2026
Autor: Pedro Paulo Nogueira Mendonça

*/
//-----------------------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define TOL e-6;

//-----------------------------------------------------------------------------

typedef struct {
  double *v; // velocidade
  double *L; // comprimento entre cada bifurcação
  double *h; // altura da saída de cada bifurcação
} StateVector;

typedef struct {
  int n;      // número de acidentes
  double H;   // altura do tanque
  double g;   // gravidade
  double rho; // densidade
  double D;   // diâmetro da tubulação
  double K;   // atrito relativo ao tubo branch da bifurcação T
  double Kr;  // atrito relativo ao tubo run da bifurcação T
  double Re;  // número de Reynolds
  double epsilon; // rugosidade da tubulação
} params_t;

params_t *par; // Informação global

//-----------------------------------------------------------------------------

// Declaração de funções

StateVector *SetDomain();
StateVector *sv_alloc();
void freeVector(StateVector *sv);

//-----------------------------------------------------------------------------

int main(){

    par = calloc(1, sizeof(params_t)); // Paprâmetros globais

    // Declaração das variáveis
    StateField *field;

    sv = SetDomain();

    SolveSistema();

    freeVector(sv);
    free(par);

    return 0;
}

//-----------------------------------------------------------------------------

StateVector *SetDomain() { // Definindo domínio inicial

  StateVector *sv;

  // Constantes
  par->n   = 10; // bifurcações
  par->H   = 10; // [m]
  par->g   = 9.80665; // [m/s²]
  par->rho = 997.05; // [kg/m³]
  par->D   = 0.05 // [m]
  par->K   = 1.5;
  par->Kr  = 0.5;
  par->epsilon = 1.5e-6; // [m]

  // Variáveis
  field = sf_alloc();

  sv->v[0] = sqrt(2.*par->g*par->H);
  sv->L[0] = 1.0; // [m]
  sv->h[0] = 0.25; // [m]

  for(int i = 1 ; i < par->n+1 ; i++) {

    sv->v[i] = sv->v[0]/(pow(2, i)); // chute inicial
    sv->L[i] = sv->L[0];
    sv->h[i] = sv->h[0];

  }

  return sv;
}

//-----------------------------------------------------------------------------

StateVector *sv_alloc() {

  StateVector *sv = calloc(1, sizeof(StateVector));

  sv->v  =  (double *) calloc( par->n+1,   sizeof(double));
  sv->L  =  (double *) calloc( par->n+1,   sizeof(double));
  sv->h  =  (double *) calloc( par->n+1,   sizeof(double));

  return sv;
}

//-----------------------------------------------------------------------------

void freeVector(StateVector *sv) {

  free(sv->v);
  free(sv->L);
  free(sv->h);

}

//-----------------------------------------------------------------------------
