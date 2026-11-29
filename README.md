# EcoHeapSort — задание № 60

Реализована пирамидальная сортировка через публичный `IEcoSortAndSearch`:
`Sort(me, base, count, size, compare)`. IID интерфейсов и CID компонента сохранены.
Прежний `IEcoHeapSort` доступен на том же объекте. Оба интерфейса имеют общий
счётчик ссылок и возвращают один указатель `IEcoUnknown`.

Алгоритм строит максимальную кучу, переносит максимум в конец массива и
итеративно восстанавливает кучу. Число сравнений — O(n log n), дополнительная
память — O(1); обмен элементов выполняется побайтово без выделения памяти.
При фиксированном размере элемента время — O(n log n); побайтовая обработка
элемента требует O(size). В коде компонента нет вызовов libc. Подписки лабораторной
№3 используют системные Eco.List1 и IEcoMemoryAllocator1; память для событий
учитывается отдельно от O(1) рабочей памяти самого алгоритма.

При `count < 2` массив и компаратор не используются. Для остальных вызовов
нулевые `base`/`compare`, нулевой `size` и переполнение `count * size` приводят
к возврату без изменений. Индексы детей вычисляются только для внутренних
узлов кучи, что предотвращает их переполнение.

Сборка и запуск Linux x86_64 (Eco.Framework по умолчанию находится рядом):

```sh
make -C AssemblyFiles/Linux/gcc_v132 -f MakefileExe TARGET=1 ARCH=x86_64 DEBUG=0
./BuildFiles/Linux/x86_64/StaticRelease/EcoHeapSort
make -C AssemblyFiles/Linux/gcc_v132 -f MakefileExe TARGET=1 ARCH=x86_64 DEBUG=1
./BuildFiles/Linux/x86_64/StaticDebug/EcoHeapSort
make -C AssemblyFiles/Linux/gcc_v132 -f Makefile TARGET=2 ARCH=x86_64 DEBUG=0
make -C AssemblyFiles/Linux/gcc_v132 -f Makefile TARGET=2 ARCH=x86_64 DEBUG=1
```

Тестовый клиент проверяет граничные параметры, порядок и побайтовую сохранность
элементов типов `int`, `long`, `float`, `double`, `long double` и структур.
Проверяются повторы, отрицательные и предельные целые значения, исходно
упорядоченные массивы, обратный порядок и сортировка по убыванию. Дополнительно
перебираются все 3280 массивов длины 0–7 над {-1, 0, 1} в обоих направлениях,
размеры около степеней двойки и пять массивов из 1024 элементов с проверкой
границ массива и ограничения числа сравнений. Проверяются получение обоих
интерфейсов через `QueryComponent`, идентичность и время жизни объекта.
Ошибка проверки возвращает ненулевой результат `EcoMain`; успешный клиент
не печатает сообщения.

Проверка внешних ссылок: `nm -u` для объектных файлов компонента и клиента
в каталогах `BuildFiles/Linux/x86_64/*/obj`. Динамическая библиотека собирается
с `-nostdlib`: `readelf -d` не должен показывать зависимости `NEEDED`, а
`nm -D --undefined-only` — внешние функции. Готовые библиотеки Eco.Framework
и системный запуск клиента остаются частью существующего окружения сборки.

Ограничения контракта: сортировка не гарантирует стабильность; вызывающий код
отвечает за доступность и выравнивание массива и согласованность компаратора
(включая правила порядка для NaN, если такие значения используются).

Сравнение скорости с `qsort` вынесено в [ComparisonFiles](ComparisonFiles/README.md).
Там находятся программа измерений, исходные данные, графики и анализ в формате
Word для раздела отчётности о производительности.

Описание лабораторной №2, схем ACOM и команд проверки:
[DesignFiles/Lab2.md](DesignFiles/Lab2.md).

## Лабораторная №3: события HeapSort

Новый исходящий интерфейс [IEcoHeapSortEvents](SharedFiles/IEcoHeapSortEvents.h)
определяет `OnSortStarted`, `OnCompare`, `OnSortSwap`, `OnHeapBuilt` и
`OnSortFinished`. Его реализует клиентский `CEcoHeapSortSink`, а компонент
предоставляет дополнительный `IEcoConnectionPointContainer`. Старые интерфейсы,
IID, CID и фабрика не изменены. Существующие схемы включения и агрегирования
лабораторной №2 сохранены.

На каждом экземпляре одна точка подключения. `Advise` проверяет интерфейс
приёмника, удерживает его и выдаёт ненулевой cookie, уникальный среди активных
подписок. `Unadvise` освобождает только указанную подписку. Cookie хранится
в клиенте вместе с соответствующей точкой подключения.

`EcoLab3` создаёт через `QueryComponent` два разных объекта A/B, проверяет их
канонические `IEcoUnknown` и подключает к обоим независимые Trace и Stats:

| Источник | Trace | Stats |
| --- | --- | --- |
| A: по возрастанию | подключён | подключён |
| B: по убыванию | подключён | подключён |

Для `[4, 1, 3, 2]` A выдаёт `[1, 2, 3, 4]` (6 сравнений, 6 обменов), B выдаёт
`[4, 3, 2, 1]` (7 сравнений, 6 обменов). После отключения Stats только от A
оба объекта сортируют повторно: Stats продолжает получать события B.
Вывод выполняется только в клиенте. Тесты проверяют результаты, счётчики,
точный порядок событий и копии массива после обменов.

Время жизни: компонент владеет памятью точки, но не удерживает её интерфейс.
Каждая внешняя ссылка на точку удерживает родительский компонент через его
контейнер (при агрегировании — контроллер). Поэтому цикла нет, а удерживаемая
точка сохраняет доступный родительский контейнер. Перечислители владеют снимками
и сильными ссылками на элементы; `Next` выдаёт дополнительные ссылки клиенту,
`Clone` копирует снимок и позицию. При частичном результате `Next`/`Skip`
возвращают `ERR_ECO_FAIL`, `Next` записывает фактическое число элементов.
`pcFetched` можно опустить только при запросе одного элемента.

События синхронные: источник и массив заимствованы на время callback.
Приёмник не изменяет массив, не сохраняет его указатель, не меняет подписки
и не освобождает ссылки вызывающего клиента во время callback. Источник
передаётся как канонический `IEcoUnknown`; Sink хранит лишь числовые метки
для сопоставления с A/B. Клиент удерживает оба источника до окончания подписок.
Ошибки обработчика не прерывают сортировку или уведомление остальных клиентов.
При нехватке памяти для снимка отдельное уведомление может быть пропущено,
но сортировка продолжается. Недопустимые параметры и `count < 2` сохраняют
прежнее поведение без callbacks.

Сборка и все проверки Linux x86_64 из корня проекта (C89):

```sh
export ECO_TOOLCHAIN=/home/PavYtr/Dev/toolchain
make -C AssemblyFiles/Linux/gcc_v132 -f MakefileLab3 TARGET=1 ARCH=x86_64 DEBUG=1 check-all
make -C AssemblyFiles/Linux/gcc_v132 -f MakefileLab3 TARGET=1 ARCH=x86_64 DEBUG=0 check-all
./BuildFiles/Linux/x86_64/StaticRelease/EcoLab3
```

`ECO_TOOLCHAIN` указывает на каталог, содержащий
`eco-x86_64-linux-gnu-gcc-13.2.0`; для системного GCC переменную можно не задавать.
После смены компилятора используйте `make -B` для полной пересборки.
Eco.Framework по умолчанию находится рядом с проектом; при необходимости
передайте `ECO_FRAMEWORK=/путь/к/Eco.Framework`. Статические клиенты регистрируют
Eco.List1 перед созданием HeapSort. Динамическому хосту также нужен доступный
Eco.List1 через интерфейсную шину; сам `.so` не линкуется с libc или Eco.List1.

Проверено: Debug/Release, 800 проверок Lab3, прежние проверки Lab1,
20/21 конфигурация Lab2 A/C, 250/262 матрицы интерфейсов, 364/378 инъекций
отказов. `check-deps` проверяет отсутствие `NEEDED` и неопределённых символов
в `.so`. UnitTest лабораторных №1, №2 и №3 прошли ASan/UBSan/LSan;
Valgrind не установлен. Логи доступны в `BuildFiles/Lab3Validation/`.

Граница проверки отказов: готовая Eco.List1 содержит дефекты обработки OOM
(утечка ссылки на allocator при неуспешном создании и отсутствие проверки
выделения очередного узла при добавлении в непустой список). Библиотека
Eco.Framework не изменена. В тестах её внутренние выделения обслуживает
реальный allocator; инъекции покрывают код проекта, запрос Eco.List1 и отказ
`List.Add` на границе интерфейса. Это не проверка устойчивости самой Eco.List1
к исчерпанию памяти. Готовые библиотеки также не инструментированы ASan.

# Project Structure

This document describes the organization of folders and files within the project repository.

## Overview

The project is organized using a strict folder naming convention, where each folder contains files of a specific type and purpose. All folder names use `PascalCase` styling and end with the `Files` suffix.

```
/
├── AssemblyFiles
├── BuildFiles
├── DependenciesFiles
├── DesignFiles
├── HeaderFiles
├── SharedFiles
├── SourceFiles
└── UnitTestFiles
```

---

## Folder Descriptions

### `AssemblyFiles`

Contains scripts, configuration files, and tools necessary for the project's build process (e.g., `Makefile`, `pom.xml`, files for CI/CD, or automation scripts).

### `BuildFiles`

Contains the compiled output files of the project (executables, DLL libraries, `.jar` files, or other build artifacts), ready for deployment or execution.

### `DependenciesFiles`

Contains third-party libraries, frameworks, and external dependencies of the project that are not part of the core source code. These can be compiled libraries or source files of external packages.

### `DesignFiles`

Contains all artifacts related to the design and planning of the project: technical specifications (TS), UML diagrams, user interface mockups (UI/UX), database schemas, and other project documentation.

### `HeaderFiles`

Contains **private** header files (`.h`, `.hpp`) that describe the internal class structures and implementation details of the ACOM/COM components. These files are not intended for public consumption by external clients.

### `SharedFiles`

Contains **public** shared ACOM/COM interface header files (`.h`, `.hpp`) and Interface Definition Language source files (`.idl` files). These files provide external clients with the necessary information to interact with your component.

### `SourceFiles`

The core folder of the project. Contains the **main source code** of the application (`.c`, `.cpp`, `.py`, `.js`, `.java`, etc.).

### `UnitTestFiles`

Contains unit test files, integration tests, and other scripts for automated testing of the code located within `SourceFiles`.
