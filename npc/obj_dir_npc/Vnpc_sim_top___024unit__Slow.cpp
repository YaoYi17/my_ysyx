// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vnpc_sim_top.h for the primary calling header

#include "Vnpc_sim_top__pch.h"


Vnpc_sim_top___024unit::Vnpc_sim_top___024unit() = default;
Vnpc_sim_top___024unit::~Vnpc_sim_top___024unit() = default;

void Vnpc_sim_top___024unit::ctor(Vnpc_sim_top__Syms* symsp, const char* namep) {
    vlSymsp = symsp;
    vlNamep = strdup(Verilated::catName(vlSymsp->name(), namep));
    // Reset structure values
}

void Vnpc_sim_top___024unit::__Vconfigure(bool first) {
    (void)first;  // Prevent unused variable warning
}

void Vnpc_sim_top___024unit::dtor() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
