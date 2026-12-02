#ifndef UHAL_GPIO_H_
#define UHAL_GPIO_H_

#include "uhal.h"
#include "uhal_assert.h"

#include <stdint.h>

typedef enum
{
  UHAL_GPIO_INPUT,
  UHAL_GPIO_OUTPUT,
  UHAL_GPIO_OUTPUT_OD
}uhal_gpio_dir_t;

typedef enum
{
  UHAL_GPIO_HIGH,
  UHAL_GPIO_LOW,
}uhal_gpio_state_t;

typedef enum
{
  UHAL_GPIO_PULLUP,
  UHAL_GPIO_PULLDOWN,
  UHAL_GPIO_NOPULL
}uhal_gpio_pull_t;

typedef struct uhal_gpio_t uhal_gpio_t;

typedef uhal_status_t(*uhal_gpio_init_t)(uhal_gpio_t *);
typedef uhal_status_t(*uhal_gpio_set_output_t)(uhal_gpio_t *, uint8_t);
typedef uint8_t(*uhal_gpio_get_input_t)(uhal_gpio_t *, uhal_status_t *);
typedef uhal_status_t(*uhal_gpio_toggle_t)(uhal_gpio_t *);

typedef struct
{
  uhal_gpio_init_t init;
  uhal_gpio_set_output_t set_output;
  uhal_gpio_get_input_t get_input;
  uhal_gpio_toggle_t toggle;
}uhal_gpio_fnc_t;

struct uhal_gpio_t
{
  uhal_gpio_fnc_t const * fnc; 

  void *cfg;
  void *data;
};

static inline uhal_status_t uhal_gpio_init(
  uhal_gpio_t * const self)
{
  UHAL_ASSERT(self);
  UHAL_ASSERT(self->fnc->init);

  return self->fnc->init(self);
}

static inline uhal_status_t uhal_gpio_set_output(
  uhal_gpio_t * const self, 
  uint8_t value)
{
  UHAL_ASSERT(self);
  UHAL_ASSERT(self->fnc->set_output);

  return self->fnc->set_output(self, value);
}

static inline uint8_t uhal_gpio_get_input(
  uhal_gpio_t * const self,
  uhal_status_t * status)
{
  UHAL_ASSERT(self);
  UHAL_ASSERT(self->fnc->get_input);

  return self->fnc->get_input(self, status);
}

static inline uhal_status_t uhal_gpio_toggle(
  uhal_gpio_t * const self)
{
  UHAL_ASSERT(self);
  UHAL_ASSERT(self->fnc->toggle);

  return self->fnc->toggle(self);
}

#endif