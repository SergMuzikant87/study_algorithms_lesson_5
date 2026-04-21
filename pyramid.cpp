#include "pyramid.h"
#include <iostream>

static pyramid_status_t status = PYRAMID_OK;

pyramid_status_t pyramid_print(int32_t * pyramid, uint32_t size)
{
    if((status = pyramid_consentsts_check(pyramid, size)) != PYRAMID_OK)
    {
        std::cout << "ERROR: Пирамида содержит некорректные значения элементов.\n";
        return status;
    }

    std::cout << "Исходный массив: ";
    for(uint32_t pos = 0; pos < size; pos ++)
    {
        std::cout << pyramid[pos] << ((pos < (size -1)) ? " " : "\n");
    }

    std::cout << "Пирамида:\n";
    for(uint32_t pos = 0; pos < size; pos ++)
    {
        if((status = pyramid_print_pos(pyramid, size, pos)) != PYRAMID_OK)
        {
            std::cout << "ERROR: Печать пирамиды завершилась с ошибкой." << "\n";
            return status;
        }
        std::cout << std::endl;
    }

    return status;
}

pyramid_status_t pyramid_print_pos(int32_t * pyramid, uint32_t size, uint32_t pos)
{
    status = PYRAMID_OK;
    uint32_t level = pyramid_level_get(pyramid, size, pos);
    if(status != PYRAMID_OK)
    {
        return status;
    }

    uint32_t up_pos = pyramid_up_pos_get(pyramid, size, pos);
    if(status != PYRAMID_OK)
    {
        if((pos == 0) && (status == PYRAMID_POS_UNDERRANGE_ERROR))
        {
            status = PYRAMID_OK;
        }
        else
        {
            return status;
        }
    }

    pyramid_elem_branch_t branch = pyramid_elem_branch_get(pyramid, size, pos);
    if(status != PYRAMID_OK)
    {
        return status;
    }

    std::cout << level << " ";
    switch(branch)
    {
        case PYRAMID_BRANCH_IS_ROOT:
        {
            std::cout << "root ";
            break;
        }
        case PYRAMID_BRANCH_IS_LEFT:
        {
            std::cout << "left(" << pyramid[up_pos] << ") " ;
            break;
        }
        case PYRAMID_BRANCH_IS_RIGHT:
        {
            std::cout << "right(" << pyramid[up_pos] << ") ";
            break;
        }
    }

    std::cout << pyramid[pos];
    return status;
}

int32_t pyramid_goto_step(int32_t * pyramid, uint32_t size, uint32_t * pos, pyramid_step_dir_t dir)
{
    const int32_t DEFAULT_VALUE = 0;
    if(size == 0)
    {
        status = PYRAMID_IS_EMPTY_ERROR;
        return DEFAULT_VALUE;
    }

    uint32_t new_pos {};
    switch (dir)
    {
        case PYRAMID_STEP_DIR_LEFT:
        {
            new_pos = pyramid_left_pos_get(pyramid, size, *pos);
            break;
        }
        case PYRAMID_STEP_DIR_RIGHT:
        {
            new_pos = pyramid_right_pos_get(pyramid, size, *pos);
            break;
        }
        case PYRAMID_STEP_DIR_UP:
        {
            new_pos = pyramid_up_pos_get(pyramid, size, *pos);
            break;
        }
        default:
        {
            status = PYRAMID_STEP_VALUE_ERROR;
            return DEFAULT_VALUE;
        }
    }

    return (status == PYRAMID_OK) ? pyramid[*pos = new_pos] : DEFAULT_VALUE;
}

uint32_t pyramid_level_get(int32_t * pyramid, uint32_t size, uint32_t pos)
{
    const uint32_t UNKNOWN = 0xFFFFFFFF;
    status = PYRAMID_OK;
    if(pos >= size)
    {
        status = PYRAMID_POS_OVERRANGE_ERROR;
        return UNKNOWN;
    }

    uint32_t level = 0;
    pos++;
    while(pos >>= 1)
    {
        level++;
    }

    return level;
}

uint32_t pyramid_up_pos_get(int32_t * pyramid, uint32_t size, uint32_t pos)
{
    const uint32_t UNKNOWN = 0xFFFFFFFF;
    status = PYRAMID_OK;
    if(pos >= size)
    {
        status = PYRAMID_POS_OVERRANGE_ERROR;
        return UNKNOWN;
    }

    if(pos == 0)
    {
        status = PYRAMID_POS_UNDERRANGE_ERROR;
        return UNKNOWN;
    }

    return (pos - 1) >> 1;
}

uint32_t pyramid_left_pos_get(int32_t * pyramid, uint32_t size, uint32_t pos)
{
    status = PYRAMID_OK;
    const uint32_t UNKNOWN = 0xFFFFFFFF;

    if(pos & 0x80000000)
    {
        status = PYRAMID_POS_OVERFLOW_ERROR;
        return UNKNOWN;
    }

    uint32_t left_pos = (pos << 1) + 1;
    if(left_pos >= size)
    {
        status = PYRAMID_POS_OVERRANGE_ERROR;
        return UNKNOWN;
    }

    return left_pos;
}

uint32_t pyramid_right_pos_get(int32_t * pyramid, uint32_t size, uint32_t pos)
{
    status = PYRAMID_OK;
    const uint32_t UNKNOWN = 0xFFFFFFFF;

    if(pos >= 0x7FFFFFFF)
    {
        status = PYRAMID_POS_OVERFLOW_ERROR;
        return UNKNOWN;
    }

    uint32_t right_pos = (pos << 1) + 2;
    if(right_pos >= size)
    {
        status = PYRAMID_POS_OVERRANGE_ERROR;
        return UNKNOWN;
    }

    return right_pos;
}

pyramid_elem_branch_t pyramid_elem_branch_get(int32_t * pyramid, uint32_t size, uint32_t pos)
{
    status = PYRAMID_OK;
    if(pos >= size)
    {
        status = PYRAMID_POS_OVERRANGE_ERROR;
        return PYRAMID_BRANCH_IS_UNKNOWN;
    }
    else if(pos & 0x00000001)
    {
        return PYRAMID_BRANCH_IS_LEFT;
    }
    else if(pos != 0)
    {
        return PYRAMID_BRANCH_IS_RIGHT;
    }
    else
    {
        return PYRAMID_BRANCH_IS_ROOT;
    }
}

pyramid_status_t pyramid_consentsts_check(int32_t * pyramid, uint32_t size)
{
    status = PYRAMID_OK;

    if(size == 0)
    {
        return status = PYRAMID_IS_EMPTY_ERROR;
    }

    enum pyramide_direction {ROOT_IS_MINIMUM, ROOT_IS_MAXIMUM};
    pyramide_direction direction = ROOT_IS_MINIMUM;
    for(uint32_t pos = 0; pos < size; pos++)
    {
        uint32_t left_pos = pyramid_left_pos_get(pyramid, size, pos);
        if((status = pyramid_status_get()) != PYRAMID_OK)
        {
            break;
        }

        if(pyramid[pos] > pyramid[left_pos])
        {
            direction = ROOT_IS_MAXIMUM;
            break;
        }
    }

    for(uint32_t pos = 0; pos < size; pos++)
    {

        uint32_t left_pos = pyramid_left_pos_get(pyramid, size, pos);
        if((status != PYRAMID_OK) && (status != PYRAMID_POS_OVERRANGE_ERROR))
        {
            return status;
        }
        else if(status == PYRAMID_OK)
        {
            if(direction == ROOT_IS_MINIMUM)
            {
                if(pyramid[pos] > pyramid[left_pos])
                {
                    return status = PYRAMID_VALUES_NOT_CONSENST_ERROR;
                }
            }
            else if(direction == ROOT_IS_MAXIMUM)
            {
                if(pyramid[pos] < pyramid[left_pos])
                {
                    return status = PYRAMID_VALUES_NOT_CONSENST_ERROR;
                }
            }
        }

        uint32_t right_pos = pyramid_right_pos_get(pyramid, size, pos);
        if((status != PYRAMID_OK) && (status != PYRAMID_POS_OVERRANGE_ERROR))
        {
            return status;
        }
        else if(status == PYRAMID_OK)
        {
            if(direction == ROOT_IS_MINIMUM)
            {
                if(pyramid[pos] > pyramid[right_pos])
                {
                    return status = PYRAMID_VALUES_NOT_CONSENST_ERROR;
                }
            }
            else if(direction == ROOT_IS_MAXIMUM)
            {
                if(pyramid[pos] < pyramid[right_pos])
                {
                    return status = PYRAMID_VALUES_NOT_CONSENST_ERROR;
                }
            }
        }

        status = PYRAMID_OK;
    }

    return status;
}

pyramid_status_t pyramid_status_get(void)
{
    return status;
}
