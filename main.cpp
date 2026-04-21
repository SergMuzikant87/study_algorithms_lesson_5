#include <iostream>
#include <clocale>
#include <cstdint>
#include "dynamic_array.h"
#include "pyramid.h"

int main(int argc, char * argv[])
{
    setlocale(LC_ALL, "Russian");

    pyramid_status_t status {PYRAMID_OK};
    uint32_t logic_size {0};
    uint32_t actual_size {0};
    uint32_t pos {0};
    int32_t * pyramid {nullptr};

    std::cout << "Начальные значения:" << std::endl;
    std::cout << "Логический размер пирамиды = " << logic_size << std::endl;
    std::cout << "Фактический размер пирамиды = " << actual_size << std::endl;
    std::cout << "Пирамида: ", print_dynamic_array(pyramid, logic_size, actual_size);

    try
    {
        while(true)
        {
            int menu {};
            typedef enum { ADDIV = 1, REMOVE, CHECK, PRINT, GET_POS, GOTO_UP, GOTO_LEFT, GOTO_RIGHT } MENU;
            std::cout << "\nМеню: \nДля добавления введите \'" << ADDIV
                      << "\' \nДля удаления введите \'" << REMOVE
                      << "\' \nДля проверки пирамиды на корректность введите \'" << CHECK
                      << "\' \nДля печати пирамиды введите \'" << PRINT
                      << "\' \nДля получения текущей позиции введите \'" << GET_POS
                      << "\' \nДля перехода по пирамиде на уровень выше введите \'" << GOTO_UP
                      << "\' \nДля перехода по пирамиде на уровень ниже влево введите \'" << GOTO_LEFT
                      << "\' \nДля перехода по пирамиде на уровень ниже вправо введите \'" << GOTO_RIGHT
                      << "\' \nДля выхода введите нечисловой символ:\n\n"
                      << std::flush;

            if(!(std::cin >> menu))
            {
                break;
            }

            switch(menu)
            {
                case ADDIV:
                {
                    while(true)
                    {
                        int value = 0;
                        std::cout << "Введите добавляемое числовое значение или нечисловой символ для выхода на уровень выше: ";
                        if(!(std::cin >> value))
                        {
                            std::cin.clear(), std::cin.ignore();
                            break;
                        }
                        append_to_dynamic_array(&pyramid, logic_size, actual_size, value);
                        std::cout << "Массив: ", print_dynamic_array(pyramid, logic_size, actual_size);
                    }
                    break;
                }
                case REMOVE:
                {
                    remove_dynamic_array_head(&pyramid, logic_size, actual_size);
                    std::cout << "Массив: ", print_dynamic_array(pyramid, logic_size, actual_size);
                }
                case CHECK:
                {
                    std::cout << ((pyramid_consentsts_check(pyramid, logic_size) == PYRAMID_OK) ? "Пирамида в порядке\n" : "Пирамида не в порядке\n");
                    break;
                }
                case PRINT:
                {
                    pyramid_print(pyramid, logic_size);
                    break;
                }

                case GOTO_UP:
                case GOTO_LEFT:
                case GOTO_RIGHT:
                {
                    pyramid_step_dir_t step_dir = (menu == GOTO_UP) ? PYRAMID_STEP_DIR_UP : (menu == GOTO_LEFT) ? PYRAMID_STEP_DIR_LEFT : PYRAMID_STEP_DIR_RIGHT;
                    pyramid_goto_step(pyramid, logic_size, &pos, step_dir);
                    status = pyramid_status_get();
                    if(status != PYRAMID_OK)
                    {
                        std::cout << "ERROR: Ошибка перехода по пирамиде. Код ошибки : " << status << "\n";
                    }
                }
                case GET_POS:
                {
                    std::cout << "Текущая позиция:\n";
                    pyramid_print_pos(pyramid, logic_size, pos);
                    status = pyramid_status_get();
                    if(status != PYRAMID_OK)
                    {
                        std::cout << "ERROR: Ошибка вывода текущей позиции пирамиды. Код ошибки : " << status << "\n";
                    }
                    std::cout << std::endl;
                    break;
                }

                default:
                {
                    std::cout << "Некорректный ввод!!!" << std::endl;
                }
            }
        }
    }
    catch(const char * error_text)
    {
        std::cout << error_text;
    }

    std::cout << "Завершение работы программы. " << std::endl;

    delete pyramid, pyramid = nullptr;
    return 0;
}
