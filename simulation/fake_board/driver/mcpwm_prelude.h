// Pretend motor hardware: remembers the pulse of every motor.
#pragma once
#include "../Arduino.h"
typedef int esp_err_t; typedef int mcpwm_timer_handle_t, mcpwm_oper_handle_t_; typedef int *mcpwm_cmpr_handle_t, *mcpwm_gen_handle_t, *mcpwm_oper_handle_t;
enum { ESP_OK = 0, MCPWM_TIMER_CLK_SRC_DEFAULT, MCPWM_TIMER_COUNT_MODE_UP, MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY, MCPWM_GEN_ACTION_HIGH, MCPWM_GEN_ACTION_LOW, MCPWM_TIMER_START_NO_STOP };
struct mcpwm_timer_config_t { int group_id, clk_src, resolution_hz, count_mode, period_ticks; }; struct mcpwm_operator_config_t { int group_id; };
struct mcpwm_comparator_config_t { struct { int update_cmp_on_tez; } flags; }; struct mcpwm_generator_config_t { int gen_gpio_num; };
extern int fakeCmp[16], fakeOn[16], fakeC, fakeG, fakeTimers, fakeOpers[2];
inline int mcpwm_new_timer(const mcpwm_timer_config_t *c, int *t) { *t = ++fakeTimers; return c->period_ticks > 65535; } inline int mcpwm_new_operator(const mcpwm_operator_config_t *o, mcpwm_oper_handle_t *) { return ++fakeOpers[o->group_id] > 3; }
inline int mcpwm_operator_connect_timer(mcpwm_oper_handle_t, int t) { return t == 0; } inline int mcpwm_new_comparator(mcpwm_oper_handle_t, const mcpwm_comparator_config_t *, int **c) { *c = &fakeCmp[fakeC++]; return 0; }
inline int mcpwm_new_generator(mcpwm_oper_handle_t, const mcpwm_generator_config_t *, int **g) { *g = &fakeOn[fakeG++]; return 0; }
#define MCPWM_GEN_TIMER_EVENT_ACTION(a, b, c) 0
#define MCPWM_GEN_COMPARE_EVENT_ACTION(a, b, c) (void(b), 0)
inline int mcpwm_generator_set_action_on_timer_event(int *, int) { return 0; } inline int mcpwm_generator_set_action_on_compare_event(int *, int) { return 0; } inline int mcpwm_timer_enable(int) { return 0; } inline int mcpwm_timer_start_stop(int, int) { return 0; }
inline int mcpwm_comparator_set_compare_value(int *c, uint32_t v) { *c = v; return 0; } inline int mcpwm_generator_set_force_level(int *g, int level, bool) { *g = level < 0; return 0; }
