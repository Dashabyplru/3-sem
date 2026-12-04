#include "stdafx.h"
#include "In.h"
#include "Error.h"


namespace In
{
    IN getin(wchar_t infile[])
    {
        IN structIn;
        structIn.size = 0;
        structIn.lines = 0;
        structIn.ignor = 0;
        structIn.text = new unsigned char[IN_MAX_LEN_TEXT]; // Выделяем память под текст

        // Заполняем локальную кодовую таблицу из глобального макроса-шаблона
        int default_table[256] = IN_CODE_TABLE;
        for (int i = 0; i < 256; i++)
        {
            structIn.code[i] = default_table[i];
        }

        // Кастомное правило по условию задания: заменяем символ 'Y' на знак '!'
        structIn.code['Y'] = '!';

        // Открываем файл в бинарном режиме чтения
        std::ifstream file(infile, std::ios::binary);
        if (!file.is_open())
        {
            ERROR_THROW(110); // Если файл не найден/не открылся, генерируем ошибку 110
        }

        int current_line = 0; // Локальный счетчик текущей строки (для фиксации позиции ошибки)
        int current_col = 0;  // Локальный счетчик текущей колонки
        unsigned char ch;

        // Посимвольно считываем весь файл до конца
        while (file.read(reinterpret_cast<char*>(&ch), sizeof(ch)))
        {
            int action = structIn.code[ch]; // Получаем правило обработки для текущего байта

            if (action == IN::T) // Символ разрешен
            {
                structIn.text[structIn.size++] = ch; // Записываем символ в результирующий буфер
                current_col++;
            }
            else if (action == IN::I) // Символ подлежит игнорированию
            {
                structIn.ignor++; // Увеличиваем счетчик пропущенных
            }
            else if (action == IN::F) // Обнаружен запрещенный символ алфавита
            {
                file.close(); // Обязательно закрываем файловый поток перед выходом
                ERROR_THROW_IN(111, current_line, current_col); // Бросаем точечное исключение 111
            }
            else // Действие подмены (в action лежит ASCII-код нового заменяющего символа, например '!')
            {
                structIn.text[structIn.size++] = static_cast<unsigned char>(action);
                current_col++;
            }

            // Переход на новую строку
            if (ch == IN_CODE_ENDL)
            {
                current_line++;
                current_col = 0;
            }
        }

        // Корректный подсчет финального количества строк
        structIn.lines = (structIn.size > 0 && current_col > 0) ? current_line + 1 : current_line;
        structIn.text[structIn.size] = '\0'; // Завершаем строку нулевым символом (Null-terminated string)

        file.close();
        return structIn;
    }
}
