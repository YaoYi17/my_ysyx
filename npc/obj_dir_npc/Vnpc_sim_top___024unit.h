// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vnpc_sim_top.h for the primary calling header

#ifndef VERILATED_VNPC_SIM_TOP___024UNIT_H_
#define VERILATED_VNPC_SIM_TOP___024UNIT_H_  // guard

#include "verilated.h"


class Vnpc_sim_top__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vnpc_sim_top___024unit final {
  public:

    // INTERNAL VARIABLES
    Vnpc_sim_top__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vnpc_sim_top___024unit();
    ~Vnpc_sim_top___024unit();
    void ctor(Vnpc_sim_top__Syms* symsp, const char* namep);
    void dtor();
    VL_UNCOPYABLE(Vnpc_sim_top___024unit);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
