#include "uhal_gpio.h"

static uhal_status_t init_gpio(uhal_gpio_t *self)
{
  (void)self;
  return UHAL_STATUS_OK;
}

int main(void)
{
  uhal_gpio_t gpio =
  {
    .fnc = NULL,
    .cfg = NULL,
    .data = NULL
  };

  uhal_gpio_fnc_t fnc =
  {
    .init = init_gpio,
    .set_output = NULL,
    .get_input = NULL,
    .toggle = NULL
  };

  gpio.fnc = &fnc;

  return uhal_gpio_init(&gpio) == UHAL_STATUS_OK ? 0 : 1;
}
