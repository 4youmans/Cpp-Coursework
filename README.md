# Практические работы по C++

Учебный репозиторий по основам C++. Внутри 11 разделов, 73 упражнения, примеры ввода и вывода, автоматические проверки и материалы по рефакторингу.

## Содержание

| Раздел | Команда | Упражнений | Исходный файл |
|---|---|---:|---|
| Типы, ввод и преобразования | `basics` | 6 | [basics.cpp](src/basics.cpp) |
| Условные конструкции | `decisions` | 15 | [decisions.cpp](src/decisions.cpp) |
| Массивы, векторы и итераторы | `sequences` | 4 | [sequences.cpp](src/sequences.cpp) |
| Контейнеры STL | `containers` | 5 | [containers.cpp](src/containers.cpp) |
| Ссылки | `references` | 6 | [references.cpp](src/references.cpp) |
| Указатели и const | `pointers` | 6 | [pointers.cpp](src/pointers.cpp) |
| Динамические объекты | `ownership` | 9 | [ownership.cpp](src/ownership.cpp) |
| Перегрузки и перечисления | `overloads` | 7 | [overloads.cpp](src/overloads.cpp) |
| Диспетчер данных | `dispatcher` | 1 | [dispatcher.cpp](src/dispatcher.cpp) |
| Рефакторинг | `refactoring` | 1 | [loading_bay.cpp](src/loading_bay.cpp) |
| Итоговое повторение | `review` | 13 | [review.cpp](src/review.cpp) |

[Условия, форматы ввода и примеры](docs/assignments.md) · [Разбор перегрузок](docs/notes.md) · [Разбор рефакторинга](docs/refactoring.md)

## Самостоятельная работа: строки и `string_view`

Решения десяти заданий по строкам и `std::string_view` на C++20 находятся в [self-study/strings](self-study/strings/README.md). Модуль собирается отдельно и не меняет основную конфигурацию курса.

## Сборка

Понадобятся CMake 3.21 или новее и компилятор с поддержкой C++.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Для генератора с одной конфигурацией исполняемый файл находится в `build/cpp_course` на Linux и macOS или `build/cpp_course.exe` на Windows. Для Visual Studio он обычно находится в `build/Release/`.

## Запуск

Список разделов и номеров упражнений

```bash
./build/cpp_course list
```

Пример вычисления с вводом через стандартный поток

```bash
echo "9 4" | ./build/cpp_course basics 2
```

В PowerShell при сборке Visual Studio команда может выглядеть так

```powershell
"9 4" | .\build\Release\cpp_course.exe basics 2
```

Программа читает данные из `stdin` и пишет результат в `stdout`. При неверном формате ввода она выводит `ERROR` и возвращает код 2. Неизвестный раздел или номер даёт `UNKNOWN` и код 1. Обычное завершение возвращает код 0.

## Проверки

Файл [tests/cases.tsv](tests/cases.tsv) содержит 100 примеров, включая граничные значения и ошибочный ввод. [Тестовый запуск](tests/course_tests.cpp) проверяет вывод, коды завершения и наличие успешного примера для каждого упражнения. Ещё 100 воспроизводимых сценариев сравнивают поведение двух реализаций очереди погрузки.

Тесты запускаются командой CTest из раздела сборки. Для редактирования примеров в TSV используйте `\n` для переноса строки и `\t` для табуляции.
