#include "ecu_manager.h"

static int fault_active = 0;

void ecu_set_fault(void)
{
    fault_active = 1;
}

int ecu_is_fault_active(void)
{
    return fault_active;
}
