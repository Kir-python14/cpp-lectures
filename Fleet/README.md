# ФизКат

## Сборка и запуск

Сборка и запуск из папки `Fleet` выполняются так.

```sh
g++ -std=c++17 -Wall -Wextra -Werror -pedantic main.cpp -o fleet
./fleet
```

Команды вводятся по одной на строку. `id` и `name` состоят из одного слова.
В дробных числах используется точка. Энергия измеряется в кВт·ч за сутки.

| Команда | Что делает |
| --- | --- |
| `add scooter id name energy score` | Добавляет электросамокат |
| `add bike id name score` | Добавляет велосипед |
| `add ebike id name energy score` | Добавляет электровелосипед |
| `add helmet id name` | Добавляет шлем |
| `add dock id name energy` | Добавляет док-станцию |
| `add lock id name` | Добавляет велосипедный замок |
| `list` | Печатает `id name` всех позиций по возрастанию `id` |
| `energy` | Печатает суммарный расход с одним знаком после точки |
| `report` | Печатает число позиций и суммарный расход на одной строке |
| `novice [score]` | Печатает технику с оценкой от `score` включительно, по умолчанию от 6 |
| `count_novice [score]` | Печатает число таких позиций |
| `focus id` | Выставляет позицию с этим `id` на витрину |
| `show_focus` | Печатает `id name` выбранной позиции или `expired` |
| `remove id` | Удаляет позицию с этим `id` |
| `quit` | Завершает программу |

Квадратные скобки в таблице обозначают необязательный аргумент.

## Пример с техосмотром и витриной

Ввод

```text
add ebike E-1 City 2.5 8
add scooter S-1 BrOkEn 1.5 9
add lock L-1 Chain
report
count_novice
focus E-1
show_focus
remove E-1
show_focus
quit
```

Вывод

```text
error: inspection rejected
2 2.5
1
E-1 City
expired
```

## Классы

Интерфейсы и операторы описаны в [Inventory.hpp](Inventory.hpp), виды
транспорта и вещей — в [Items.hpp](Items.hpp). Стрелка `->` ведёт от
производного класса к его базовому классу.

```text
NamedItem -> InventoryItem
Transport -> NamedItem
Bike      -> Transport
Scooter   -> Transport, EnergyConsumer
ElectricBike -> Bike, EnergyConsumer
Helmet    -> NamedItem
Dock      -> NamedItem, EnergyConsumer
Lock      -> NamedItem
```

У `Scooter`, `ElectricBike` и `Dock` по два базовых класса. Общих предков у
этих пар нет, поэтому виртуальное наследование не нужно. `operator<<`
вызывает виртуальный `Describe`, `operator<` сортирует по `id`, а
`operator==` помогает проверять, что `id` ещё не занят.

## Владение, шаблон и ошибки

- `ReadItem` возвращает новый объект в `unique_ptr`. В `Fleet::Add`
  транспорт ещё принадлежит `unique_ptr` во время техосмотра.
- Принятая позиция переходит в `shared_ptr`. Парк хранит такие указатели
  в векторе внутри `Registry<InventoryItem>` из [Registry.hpp](Registry.hpp).
  Шаблон `Registry<T>` управляет добавлением, поиском и удалением по `id`.
- В [Fleet.hpp](Fleet.hpp) витрина хранит `weak_ptr`. `show_focus` временно
  получает `shared_ptr` через `lock()`. После удаления позиции из парка
  `lock()` возвращает пустой указатель.
- `InspectionError` возникает, если в имени транспорта есть `broken`
  в любом регистре. `CommandError` возникает при неверных аргументах,
  неизвестной команде, повторном `id` или обращении к отсутствующему `id`.
  Оба исключения наследуются от `FleetError` из [Errors.hpp](Errors.hpp).
  Ошибки печатаются в `main`.

Креативная часть включает вещь `Lock` с командой `add lock` и отчёт
`count_novice`. Список `novice` и отчёт используют один метод `IsForNovice`.
