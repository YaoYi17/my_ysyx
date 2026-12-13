// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vnpc_sim_top.h for the primary calling header

#include "Vnpc_sim_top__pch.h"

void Vnpc_sim_top___024root___ctor_var_reset(Vnpc_sim_top___024root* vlSelf);

Vnpc_sim_top___024root::Vnpc_sim_top___024root(Vnpc_sim_top__Syms* symsp, const char* namep)
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vnpc_sim_top___024root___ctor_var_reset(this);
}

void Vnpc_sim_top___024root::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

Vnpc_sim_top___024root::~Vnpc_sim_top___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
