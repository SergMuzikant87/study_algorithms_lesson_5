#include <iostream>
#include "dynamic_array.h"

void print_dynamic_array(int32_t * arr, uint32_t logic_size, uint32_t actual_size)
{
    if(!dynamic_array_is_consenst(arr, logic_size, actual_size))
    {
        throw "\nERROR: Функция \'print_dynamic_array\'. Некорректный массив на входе.\n";
    }

    if(arr != nullptr)
    {
        for(unsigned int index = 0; index < actual_size; index++)
        {
            (index < logic_size) ? std::cout << arr[index] : std::cout << "_";
            std::cout << ((index < (actual_size - 1)) ? " " : "");
        }
    }
    std::cout << std::endl;
}

void append_to_dynamic_array(int32_t ** arr, uint32_t & logic_size, uint32_t & actual_size, int32_t value)
{
    if(!dynamic_array_is_consenst(*arr, logic_size, actual_size))
    {
        throw "\nERROR: Функция \'append_to_dynamic_array\'. Некорректный массив на входе.\n";
    }

    if((*arr) != nullptr)
    {
        if(logic_size >= actual_size)
        {
            actual_size <<= 1;
            int32_t * arr_new = new int32_t[actual_size];
            for(unsigned int index = 0; index < (actual_size >> 1); index++)
            {
                arr_new[index] = (*arr)[index];
            }
            delete [] (*arr), (*arr) = arr_new;
        }
    }
    else
    {
        actual_size = 2;
        (*arr) = new int32_t[actual_size];
    }

    (*arr)[logic_size++] = value;
}

void remove_dynamic_array_head(int32_t ** arr, uint32_t & logic_size, uint32_t & actual_size)
{
    if(!dynamic_array_is_consenst(*arr, logic_size, actual_size))
    {
        throw "\nERROR: Функция \'remove_dynamic_array_head\'. Некорректный массив на входе.\n";
    }

    if((*arr) != nullptr)
    {
        if(logic_size > 1)
        {
            for(uint32_t index = 0; index < (logic_size - 1); index++)
            {
                (*arr)[index] = (*arr)[index + 1];
            }
            --logic_size;

            if((logic_size * 3) <= actual_size)
            {
                actual_size /= 3;
                int32_t * arr_new = new int32_t[actual_size];
                for(uint32_t index = 0; index < logic_size; index++)
                {
                    arr_new[index] = (*arr)[index];
                }
                delete [] (*arr), (*arr) = arr_new;
            }
        }
        else
        {
            delete (*arr), (*arr) = nullptr;
            logic_size = 0;
            actual_size = 0;
        }
    }
}

bool dynamic_array_is_consenst(int32_t * arr, uint32_t logic_size, uint32_t actual_size)
{
    return
    !
    (
        (logic_size > actual_size)
        ||
        ((arr == nullptr) && ( logic_size || actual_size))
        ||
        ((arr != nullptr) && (actual_size == 0))
    );
}

int32_t * create_and_random_init_dynamic_array(uint32_t & size, int32_t minimum, int32_t maximum)
{
    if(size == 0)
    {
        return nullptr;
    }

    if(minimum >= maximum)
    {
        size = 0;
        return nullptr;
    }

    int32_t * arr = new int32_t[size];
    for(uint32_t index = 0; index < size; index++)
    {
        // Затем перемешиваем эти неопределённые значения, тем самым инициализируем массив значениями, которые ещё больше похожи на случайные
        arr[index] = ( ((arr[index] ^ arr[size - index - 1]) + (arr[0]/3))  %  789 ) & 0x000FFFFF;
        arr[index] %= (maximum - minimum + 1);
        arr[index] += minimum;
    }

    return arr;
}

