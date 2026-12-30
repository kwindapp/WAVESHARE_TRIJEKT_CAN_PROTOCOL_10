#ifndef SCREENECU_H
#define SCREENECU_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

lv_obj_t *screenecu_create(lv_obj_t *parent);
lv_obj_t *screenecu_value_label(int index);

#ifdef __cplusplus
}
#endif

#endif