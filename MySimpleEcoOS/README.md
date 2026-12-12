# Лабораторная №4. Мьютекс ARM, вариант 30

Eco OS для Raspberry Pi 3B, AArch64. Компонент `Eco.Mutex1Lab`, планировщик
`Eco.TaskScheduler1Lab` и клиент `MySimpleEcoOS` собраны по шаблону
`Eco.Lab4_20261202.zip`. Команды выполняются из корня репозитория.

## Быстрый запуск

В текущем окружении зависимости уже находятся в соседнем каталоге
`../Eco.Lab4-deps`. Для Lab4 используйте отдельный терминал, чтобы сохранить
настройки Linux для работ №1–3.

```bash
export ECO_TOOLCHAIN="$PWD/../Eco.Lab4-deps/toolchains"
export ECO_FRAMEWORK="$PWD/../Eco.Lab4-deps/Eco.Framework"
lab4=MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
make -C "$lab4" TARGET=1 DEBUG=0
"$lab4/run.sh"
```

Сборка автоматически создаёт обе статические библиотеки, `kernel.elf`,
`kernel8.img`, `kernel.map` и дизассемблированный `kernel.list`.
Для отладочной сборки передайте `DEBUG=1`. При смене Framework или компилятора
выполните `make -B -C "$lab4"`. Для статической сборки `ECO_FRAMEWORK_RT` не требуется.

- `run.sh` запускает `qemu-system-aarch64 -M raspi3b` с GTK и UART в терминале.
- `ECO_DISPLAY=none "$lab4/run.sh"` запускает образ без окна. Выход по Ctrl+C.
- `code "$lab4/Eco.MySimpleEcoOS.code-workspace"` открывает проекты в VS Code.
  Задача `Lab4 build` собирает образ, `Lab4 QEMU` собирает и запускает его.

## Настройка чистой копии на Arch Linux x86_64

При необходимости установите пакеты. Команда с `-Syu` обновляет систему.

```bash
sudo pacman -Syu --needed base-devel git wget unzip qemu-system-aarch64 qemu-ui-gtk
qemu-system-aarch64 -machine help | grep -w raspi3b
```

Задайте `ECO_TOOLCHAIN` и `ECO_FRAMEWORK` как в блоке выше. Положите
`Eco.Framework_20261201.zip` в соседний каталог `../materials`.
Распаковывайте его в отдельный пустой каталог. Все заголовки и библиотеки,
включая Mailbox и Virtual FrameBuffer, должны быть из этого архива.
Шаблон уже включён в исходники в необходимом объёме.

```bash
mkdir -p "$ECO_TOOLCHAIN" "$ECO_FRAMEWORK"
unzip -q ../materials/Eco.Framework_20261201.zip -d "$ECO_FRAMEWORK"
(
    set -e
    cd "$ECO_TOOLCHAIN"
    pkg=xpack-aarch64-none-elf-gcc-13.2.1-1.1-linux-x64.tar.gz
    url=https://github.com/xpack-dev-tools/aarch64-none-elf-gcc-xpack/releases/download/v13.2.1-1.1
    wget "$url/$pkg" "$url/$pkg.sha"
    sha256sum --check "$pkg.sha"
    tar -xzf "$pkg"
)
export PATH="$ECO_TOOLCHAIN/xpack-aarch64-none-elf-gcc-13.2.1-1.1/bin:$PATH"
aarch64-none-elf-gcc -dumpmachine
```

Для цели `aarch64-none-elf` выполните команды сборки и запуска из первого блока.
В `startup.ld` секция `.data` выровнена по границе страницы, чтобы разделить
сегменты кода RX и данных RW. Точка входа `_start` остаётся по адресу `0x80000`.
Перед обращением к атомарным полям `EcoMain` включает тождественное отображение
памяти EL1 с типом Normal Shareable для ОЗУ и Device для периферии.

## Что показывает демонстрация

Обе задачи делают по 1000 инкрементов. Между чтением и записью счётчика каждая
вызывает `Yield`. При первом переключении вторая задача успевает захватить
отдельный мьютекс и пытается снять чужую блокировку первого. Первая задача
проверяет, что вторая ещё не вошла в её критическую секцию.

Ожидаются `Foreign UnLock ignored`, `Second mutex independent`, ноль
одновременных входов, итог 2000 и `PASS Lab4`. Счётчик `Contended attempts`
показывает число вызовов `Lock`, начатых при занятой секции. После освобождения
интерфейсов UART выводит `Eco OS idle`. Процессор ждёт в `WFI`, окно остаётся открытым.

## Контракт и ограничения

- Шина выдаёт стандартный `IEcoMutex1` по `CID_EcoMutex1Lab`. Нулевой владелец
  означает свободный мьютекс. `LDAXR` и `STXR` захватывают его с семантикой
  acquire. Владелец записывает ноль через `STLR` с семантикой release.
- В поставке шаблона `Yield`, `SuspendTask` и `ResumeTask` не переключали задачи.
  В Lab4 работает кооперативный `IEcoTask1::Yield` с отдельными стеками на ядре 0.
  Новый интерфейс планировщика `IEcoCurrentTask1` выдаёт ссылку на текущую
  `IEcoTask1`. При конкуренции `Lock` уступает управление и повторяет попытку.
- Вызывайте `Lock` только внутри задачи. Вне задачи вызов останавливает
  выполнение через `BRK`. Повторный `Lock` владельца ничего не меняет.
  Для освобождения достаточно одного `UnLock`. Чужой и лишний `UnLock` игнорируются.
  Задача должна освободить мьютекс до завершения и до последнего `Release`.
- Статические пулы рассчитаны на три задачи и четыре мьютекса. При исчерпании
  пула фабрика возвращает `ERR_ECO_OUTOFMEMORY`. Статическое размещение мьютексов
  исключает повреждение соседнего блока шины, обнаруженное при последовательных
  выделениях памяти в поставке Eco.MemoryManager1 для AArch64.
