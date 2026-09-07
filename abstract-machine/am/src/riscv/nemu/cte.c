#include <am.h>
#include <riscv/riscv.h>
#include <klib.h>

static Context* (*user_handler)(Event, Context*) = NULL;

Context* __am_irq_handle(Context *c) {
  if (user_handler) {
    Event ev = {0};

    //if (c->mcause == 11){
    //  c->mepc += 4;
    //}
    switch (c->mcause) {
      case 11:
        c->mepc += 4;

        if (c->GPR1 == (uintptr_t)-1){
          ev.event = EVENT_YIELD;
        }else{
          ev.event = EVENT_ERROR;
        }
        break;
      default:
        ev.event = EVENT_ERROR;
        printf("Unknown cause: %d\n", c->mcause);
        break;
    }

    c = user_handler(ev, c);
    assert(c != NULL);
  }

  return c;
}

extern void __am_asm_trap(void);

bool cte_init(Context*(*handler)(Event, Context*)) {
  // initialize exception entry
  asm volatile("csrw mtvec, %0" : : "r"(__am_asm_trap));

  // register event handler
  user_handler = handler;

  return true;
}

Context *kcontext(Area kstack, void (*entry)(void *), void *arg) {
  Context *c = (Context *)(kstack.end - sizeof(Context));

  for (int i = 0; i < sizeof(Context); i++){
    ((uint8_t *)c)[i] = 0;
  }

  c->mepc    = (uintptr_t)entry;
  c->mstatus = 0x00001800;
  c->gpr[10] = (uintptr_t)arg;
  c->gpr[2]  = (uintptr_t)kstack.end;

  return c;
}

void yield() {
#ifdef __riscv_e
  asm volatile("li a5, -1; ecall");
#else
  asm volatile("li a7, -1; ecall");
#endif
}

bool ienabled() {
  return false;
}

void iset(bool enable) {
}
