#pragma once
#include <cstdint>

enum pyramid_elem_branch_t
{
    PYRAMID_BRANCH_IS_ROOT,
    PYRAMID_BRANCH_IS_LEFT,
    PYRAMID_BRANCH_IS_RIGHT,
    PYRAMID_BRANCH_IS_UNKNOWN
};

enum pyramid_step_dir_t
{
    PYRAMID_STEP_DIR_UP,
    PYRAMID_STEP_DIR_LEFT,
    PYRAMID_STEP_DIR_RIGHT
};

enum pyramid_status_t
{
    PYRAMID_OK,
    PYRAMID_IS_EMPTY_ERROR,
    PYRAMID_VALUES_NOT_CONSENST_ERROR,
    PYRAMID_POS_UNDERRANGE_ERROR,
    PYRAMID_POS_OVERRANGE_ERROR,
    PYRAMID_POS_OVERFLOW_ERROR,
    PYRAMID_LEVEL_ERROR_ERROR,
    PYRAMID_STEP_VALUE_ERROR,
    PYRAMID_BRANCH_ERROR
};

pyramid_status_t pyramid_print(int32_t * pyramid, uint32_t size);
pyramid_status_t pyramid_print_pos(int32_t * pyramid, uint32_t size, uint32_t pos);
int32_t pyramid_goto_step(int32_t * pyramid, uint32_t size, uint32_t * pos, pyramid_step_dir_t dir);
uint32_t pyramid_level_get(int32_t * pyramid, uint32_t size, uint32_t pos);
uint32_t pyramid_left_pos_get(int32_t * pyramid, uint32_t size, uint32_t pos);
uint32_t pyramid_right_pos_get(int32_t * pyramid, uint32_t size, uint32_t pos);
uint32_t pyramid_up_pos_get(int32_t * pyramid, uint32_t size, uint32_t pos);
pyramid_elem_branch_t pyramid_elem_branch_get(int32_t * pyramid, uint32_t size, uint32_t pos);
pyramid_status_t pyramid_status_get(void);
pyramid_status_t pyramid_consentsts_check(int32_t * pyramid, uint32_t size);

