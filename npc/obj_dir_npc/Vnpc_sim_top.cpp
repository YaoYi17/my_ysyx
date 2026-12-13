// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vnpc_sim_top__pch.h"
#include "verilated_vcd_c.h"

//============================================================
// Constructors

Vnpc_sim_top::Vnpc_sim_top(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vnpc_sim_top__Syms(contextp(), _vcname__, this)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , clock{vlSymsp->TOP.clock}
    , reset{vlSymsp->TOP.reset}
    , __PVT____024unit{vlSymsp->TOP.__PVT____024unit}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
    contextp()->traceBaseModelCbAdd(
        [this](VerilatedTraceBaseC* tfp, int levels, int options) { traceBaseModel(tfp, levels, options); });
}

Vnpc_sim_top::Vnpc_sim_top(const char* _vcname__)
    : Vnpc_sim_top(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vnpc_sim_top::~Vnpc_sim_top() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vnpc_sim_top___024root___eval_debug_assertions(Vnpc_sim_top___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vnpc_sim_top___024root___eval_static(Vnpc_sim_top___024root* vlSelf);
VL_ATTR_COLD void Vnpc_sim_top___024root___eval_initial(Vnpc_sim_top___024root* vlSelf);
VL_ATTR_COLD bool Vnpc_sim_top___024root___eval_stl(Vnpc_sim_top___024root* vlSelf, CData/*0:0*/ firstIteration);
void Vnpc_sim_top___024root___eval_sample(Vnpc_sim_top___024root* vlSelf);
bool Vnpc_sim_top___024root___eval_ico(Vnpc_sim_top___024root* vlSelf, CData/*0:0*/ firstIteration);
bool Vnpc_sim_top___024root___eval_act(Vnpc_sim_top___024root* vlSelf);
bool Vnpc_sim_top___024root___eval_inact(Vnpc_sim_top___024root* vlSelf);
bool Vnpc_sim_top___024root___eval_nba(Vnpc_sim_top___024root* vlSelf);
bool Vnpc_sim_top___024root___eval_obs(Vnpc_sim_top___024root* vlSelf);
bool Vnpc_sim_top___024root___eval_react(Vnpc_sim_top___024root* vlSelf);
void Vnpc_sim_top___024root___eval_postponed(Vnpc_sim_top___024root* vlSelf);
VL_ATTR_COLD void Vnpc_sim_top___024root___eval_final(Vnpc_sim_top___024root* vlSelf);
VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__stl(Vnpc_sim_top___024root* vlSelf);
VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__ico(Vnpc_sim_top___024root* vlSelf);
VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__act(Vnpc_sim_top___024root* vlSelf);
VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__nba(Vnpc_sim_top___024root* vlSelf);
VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__obs(Vnpc_sim_top___024root* vlSelf);
VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__react(Vnpc_sim_top___024root* vlSelf);

void Vnpc_sim_top::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vnpc_sim_top::eval_step\n"); );
    m_evalLoop.eval();
}

void Vnpc_sim_top::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vnpc_sim_top___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_activity = true;
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vnpc_sim_top::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vnpc_sim_top::evalStatic() {
    Vnpc_sim_top___024root___eval_static(&(vlSymsp->TOP));
}

void Vnpc_sim_top::evalInitial() {
    Vnpc_sim_top___024root___eval_initial(&(vlSymsp->TOP));
}

bool Vnpc_sim_top::evalStl(bool firstIteration) {
    return Vnpc_sim_top___024root___eval_stl(&(vlSymsp->TOP), firstIteration);
}

void Vnpc_sim_top::evalSample() {
    Vnpc_sim_top___024root___eval_sample(&(vlSymsp->TOP));
}

bool Vnpc_sim_top::evalIco(bool firstIteration) {
    return Vnpc_sim_top___024root___eval_ico(&(vlSymsp->TOP), firstIteration);
}

bool Vnpc_sim_top::evalAct() {
    return Vnpc_sim_top___024root___eval_act(&(vlSymsp->TOP));
}

bool Vnpc_sim_top::evalInact() {
    return Vnpc_sim_top___024root___eval_inact(&(vlSymsp->TOP));
}

bool Vnpc_sim_top::evalNba() {
    return Vnpc_sim_top___024root___eval_nba(&(vlSymsp->TOP));
}

bool Vnpc_sim_top::evalObs() {
    return Vnpc_sim_top___024root___eval_obs(&(vlSymsp->TOP));
}

bool Vnpc_sim_top::evalReact() {
    return Vnpc_sim_top___024root___eval_react(&(vlSymsp->TOP));
}

void Vnpc_sim_top::evalPostponed() {
    Vnpc_sim_top___024root___eval_postponed(&(vlSymsp->TOP));
}

void Vnpc_sim_top::evalFinal() {
    Vnpc_sim_top___024root___eval_final(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vnpc_sim_top::dumpTriggersStl() {
    Vnpc_sim_top___024root___eval_dump_triggers__stl(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vnpc_sim_top::dumpTriggersIco() {
    Vnpc_sim_top___024root___eval_dump_triggers__ico(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vnpc_sim_top::dumpTriggersAct() {
    Vnpc_sim_top___024root___eval_dump_triggers__act(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vnpc_sim_top::dumpTriggersNba() {
    Vnpc_sim_top___024root___eval_dump_triggers__nba(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vnpc_sim_top::dumpTriggersObs() {
    Vnpc_sim_top___024root___eval_dump_triggers__obs(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vnpc_sim_top::dumpTriggersReact() {
    Vnpc_sim_top___024root___eval_dump_triggers__react(&(vlSymsp->TOP));
}

//============================================================
// Events and timing
bool Vnpc_sim_top::eventsPending() { return false; }

uint64_t Vnpc_sim_top::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vnpc_sim_top::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vnpc_sim_top::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vnpc_sim_top::hierName() const { return vlSymsp->name(); }
const char* Vnpc_sim_top::modelName() const { return "Vnpc_sim_top"; }
unsigned Vnpc_sim_top::threads() const { return 1; }
void Vnpc_sim_top::prepareClone() const { contextp()->prepareClone(); }
void Vnpc_sim_top::atClone() const {
    contextp()->threadPoolpOnClone();
}
std::unique_ptr<VerilatedTraceConfig> Vnpc_sim_top::traceConfig() const {
    return std::unique_ptr<VerilatedTraceConfig>{new VerilatedTraceConfig{false}};
};

//============================================================
// Trace configuration

void Vnpc_sim_top___024root__trace_decl_types(VerilatedVcd* tracep);

void Vnpc_sim_top___024root__trace_init_top(Vnpc_sim_top___024root* vlSelf, VerilatedVcd* tracep);

VL_ATTR_COLD static void trace_init(void* voidSelf, VerilatedVcd* tracep, uint32_t code) {
    // Callback from tracep->open()
    Vnpc_sim_top___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vnpc_sim_top___024root*>(voidSelf);
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (!vlSymsp->_vm_contextp__->calcUnusedSigs()) {
        VL_FATAL_MT(__FILE__, __LINE__, __FILE__,
            "Turning on wave traces requires Verilated::traceEverOn(true) call before time 0.");
    }
    vlSymsp->__Vm_baseCode = code;
    tracep->pushPrefix(vlSymsp->name(), VerilatedTracePrefixType::SCOPE_MODULE);
    Vnpc_sim_top___024root__trace_decl_types(tracep);
    Vnpc_sim_top___024root__trace_init_top(vlSelf, tracep);
    tracep->popPrefix();
}

VL_ATTR_COLD void Vnpc_sim_top___024root__trace_register(Vnpc_sim_top___024root* vlSelf, VerilatedVcd* tracep);

VL_ATTR_COLD void Vnpc_sim_top::traceBaseModel(VerilatedTraceBaseC* tfp, int levels, int options) {
    (void)levels; (void)options;
    VerilatedVcdC* const stfp = dynamic_cast<VerilatedVcdC*>(tfp);
    if (VL_UNLIKELY(!stfp)) {
        vl_fatal(__FILE__, __LINE__, __FILE__,"'Vnpc_sim_top::trace()' called on non-VerilatedVcdC object;"
            " use --trace-fst with VerilatedFst object, and --trace-vcd with VerilatedVcd object");
    }
    stfp->spTrace()->addModel(this);
    stfp->spTrace()->addInitCb(&trace_init, &(vlSymsp->TOP), name(), false, 287);
    Vnpc_sim_top___024root__trace_register(&(vlSymsp->TOP), stfp->spTrace());
}
