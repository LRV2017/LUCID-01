#pragma once
#include <stdbool.h>
#include "lucid_board.h"
void lucid_ui_init(void);
void lucid_ui_render(const lucid_hw_status_t *hw,unsigned selection,bool detail);
void lucid_ui_clear(void);
