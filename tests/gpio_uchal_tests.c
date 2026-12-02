#include "unity.h"
#include "uhal_gpio.h"

#include <stdint.h>

static uhal_status_t gpio_test_init(uhal_gpio_t * const self);
static uhal_status_t gpio_test_set_output(uhal_gpio_t * const self,
  uint8_t value);
static uint8_t gpio_test_get_input(uhal_gpio_t * const self,
  uhal_status_t *status);
static uhal_status_t gpio_test_toggle(uhal_gpio_t * const self);

static int failed_hook;
static uint8_t last_output;

static const uhal_gpio_fnc_t gpio_test_fnc =
{
  .init       = gpio_test_init,
  .set_output = gpio_test_set_output,
  .get_input  = gpio_test_get_input,
  .toggle     = gpio_test_toggle
};

static uhal_gpio_t gpio_test =
{
  .fnc = &gpio_test_fnc,
  .cfg = NULL,
  .data = NULL
};

static uhal_status_t gpio_test_init(uhal_gpio_t * const self)
{
  (void)self;
  return UHAL_STATUS_OK;
}

static uhal_status_t gpio_test_set_output(uhal_gpio_t * const self,
  uint8_t value)
{
  (void)self;
  last_output = value;
  return UHAL_STATUS_OK;
}

static uint8_t gpio_test_get_input(uhal_gpio_t * const self,
  uhal_status_t *status)
{
  (void)self;
  if(status != NULL)
  {
    *status = UHAL_STATUS_OK;
  }

  return 1;
}

static uhal_status_t gpio_test_toggle(uhal_gpio_t * const self)
{
  (void)self;
  last_output = (uint8_t)(last_output == 0U ? 1U : 0U);
  return UHAL_STATUS_OK;
}

void uhal_assert_hook(const char *file, int line)
{
  (void)file;
  (void)line;
  failed_hook = 1;
}

void setUp(void)
{
  failed_hook = 0;
  last_output = 0;
}

void tearDown(void)
{

}

void uhal_gpio_dispatch_test(void)
{
  TEST_ASSERT_EQUAL_PTR(gpio_test.fnc, &gpio_test_fnc);
  TEST_ASSERT_EQUAL_PTR(gpio_test.cfg, NULL);
  TEST_ASSERT_EQUAL_PTR(gpio_test.data, NULL);
  TEST_ASSERT_EQUAL_INT(failed_hook, 0);
}

void uhal_gpio_init_test(void)
{
  TEST_ASSERT_EQUAL_INT(uhal_gpio_init(&gpio_test), UHAL_STATUS_OK);
}

void uhal_gpio_set_output_test(void)
{
  TEST_ASSERT_EQUAL_INT(uhal_gpio_set_output(&gpio_test, 7), UHAL_STATUS_OK);
  TEST_ASSERT_EQUAL_UINT8(last_output, 7);
}

void uhal_gpio_get_input_test(void)
{
  uhal_status_t status = UHAL_STATUS_ERROR;

  TEST_ASSERT_EQUAL_UINT8(uhal_gpio_get_input(&gpio_test, &status), 1);
  TEST_ASSERT_EQUAL_INT(status, UHAL_STATUS_OK);
}

void uhal_gpio_toggle_test(void)
{
  last_output = 0;

  TEST_ASSERT_EQUAL_INT(uhal_gpio_toggle(&gpio_test), UHAL_STATUS_OK);
  TEST_ASSERT_EQUAL_UINT8(last_output, 1);
}

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;

  UNITY_BEGIN();

  RUN_TEST(uhal_gpio_dispatch_test);
  RUN_TEST(uhal_gpio_init_test);
  RUN_TEST(uhal_gpio_set_output_test);
  RUN_TEST(uhal_gpio_get_input_test);
  RUN_TEST(uhal_gpio_toggle_test);

  return UNITY_END();
}