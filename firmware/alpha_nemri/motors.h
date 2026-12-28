// Nine motor signals from the ESP32-S3's own motor hardware (MCPWM), in steps of 0.3 microseconds.
#pragma once
#include <driver/mcpwm_prelude.h>
const uint32_t TICKS_PER_US_X10 = 32, PWM_PERIOD = 64000;   // 3.2 MHz, 50 pulses per second

class Motors {
  mcpwm_cmpr_handle_t cmp_[9] = {};
  mcpwm_gen_handle_t  gen_[9] = {};
  bool ok_ = false;
 public:
  bool begin(const int *pin, int n) {
    mcpwm_timer_handle_t timer[2] = {};
    mcpwm_oper_handle_t  oper = nullptr;
    esp_err_t e = ESP_OK;
    for (int i = 0; i < n && e == ESP_OK; i++) {
      int group = i / 6;
      if (i % 6 == 0) {
        mcpwm_timer_config_t t = {}; t.group_id = group; t.clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT; t.resolution_hz = TICKS_PER_US_X10 * 100000; t.count_mode = MCPWM_TIMER_COUNT_MODE_UP; t.period_ticks = PWM_PERIOD;
        e = mcpwm_new_timer(&t, &timer[group]); if (e) break;
      }
      if (i % 2 == 0) { mcpwm_operator_config_t o = {}; o.group_id = group; e = mcpwm_new_operator(&o, &oper); if (!e) e = mcpwm_operator_connect_timer(oper, timer[group]); if (e) break; }
      mcpwm_comparator_config_t c = {}; c.flags.update_cmp_on_tez = true;      // a new value waits for the next pulse, so no pulse is ever cut
      mcpwm_generator_config_t g = {}; g.gen_gpio_num = pin[i];
      if ((e = mcpwm_new_comparator(oper, &c, &cmp_[i])) || (e = mcpwm_new_generator(oper, &g, &gen_[i]))) break;
      e = mcpwm_generator_set_force_level(gen_[i], 0, true); if (e) break;      // silent until the first write
      e = mcpwm_generator_set_action_on_timer_event(gen_[i], MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY, MCPWM_GEN_ACTION_HIGH)); if (e) break;
      e = mcpwm_generator_set_action_on_compare_event(gen_[i], MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, cmp_[i], MCPWM_GEN_ACTION_LOW));
    }
    for (int k = 0; k < 2 && e == ESP_OK; k++) if (timer[k]) { e = mcpwm_timer_enable(timer[k]); if (!e) e = mcpwm_timer_start_stop(timer[k], MCPWM_TIMER_START_NO_STOP); }
    return ok_ = e == ESP_OK;
  }
  void write(int i, float us) { if (ok_) { mcpwm_comparator_set_compare_value(cmp_[i], (uint32_t)(us * TICKS_PER_US_X10 / 10 + 0.5f)); mcpwm_generator_set_force_level(gen_[i], -1, true); } }
  void off(int i) { if (ok_) mcpwm_generator_set_force_level(gen_[i], 0, true); }
};
