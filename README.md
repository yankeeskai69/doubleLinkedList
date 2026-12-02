<div align="center">

# Double Linked List

**Двусвязный список строк на чистом C**

![Language](https://img.shields.io/badge/language-C-00599C?style=flat-square&logo=c&logoColor=white)
![Standard](https://img.shields.io/badge/standard-C99-blue?style=flat-square)
![Build](https://img.shields.io/badge/build-Makefile-informational?style=flat-square)
![Type](https://img.shields.io/badge/type-educational-orange?style=flat-square)

</div>

---

## О проекте

Учебная реализация двусвязного списка, который хранит строки (`char *`). Без сторонних библиотек, только стандартная библиотека C.

Проект сделан, чтобы разобраться, как устроены списки «под капотом»: как работают указатели `prev` / `next`, как аккуратно обрабатывать краевые случаи (пустой список, один элемент, голова и хвост) и как управлять динамической памятью.

## Возможности

- Создание списка
- Добавление в начало и в конец — `O(1)`
- Удаление с начала и с конца — `O(1)`
- Вставка, удаление, чтение и замена по индексу — `O(n)`
- Получение размера списка — `O(1)`
- Вывод содержимого в консоль

## Структура репозитория

```
.
├── doubleLinkedList.h   # типы данных и объявления функций
├── doubleLinkedList.c   # реализация списка
├── Makefile             # сборка проекта
└── README.md
```

## Устройство

```c
typedef struct Node {
    char *data;          // строка
    struct Node *prev;   // предыдущий узел
    struct Node *next;   // следующий узел
} Node;

typedef struct List {
    Node *head;          // первый узел
    Node *tail;          // последний узел
    size_t size;         // количество элементов
} List;
```

```
NULL <── [ head ] <-> [ ... ] <-> [ tail ] ──> NULL
```

## API

| Функция | Описание | Сложность |
|---|---|:---:|
| `List *list_create(void)` | Создаёт пустой список | `O(1)` |
| `bool list_push_front(List *list, char *value)` | Добавляет элемент в начало | `O(1)` |
| `bool list_push_back(List *list, char *value)` | Добавляет элемент в конец | `O(1)` |
| `bool list_pop_front(List *list)` | Удаляет первый элемент | `O(1)` |
| `bool list_pop_back(List *list)` | Удаляет последний элемент | `O(1)` |
| `bool list_insert(List *list, size_t idx, char *value)` | Вставляет элемент по индексу | `O(n)` |
| `bool list_remove(List *list, size_t idx)` | Удаляет элемент по индексу | `O(n)` |
| `char *list_get(const List *list, size_t idx)` | Возвращает строку по индексу | `O(n)` |
| `bool list_set(List *list, size_t idx, char *value)` | Заменяет строку по индексу | `O(n)` |
| `size_t list_size(const List *list)` | Возвращает размер списка | `O(1)` |
| `void list_print_info(const List *list)` | Печатает список в консоль | `O(n²)` |

Функции, которые могут завершиться неудачей, возвращают `bool` (`false` — ошибка: `NULL`-список, выход за границы, нехватка памяти). `list_get` в случае ошибки возвращает `NULL`.

## Сборка и запуск

Нужны компилятор `gcc` и `make` (например, через MinGW или MSYS2). Makefile рассчитан на Windows: результат сборки называется `main.exe`, а очистка использует команду `del`.

| Команда | Что делает |
|---|---|
| `make` | Собирает проект и создаёт `main.exe` |
| `make debug` | Пересобирает проект с отладочной информацией (`-g`) и санитайзерами `address` и `undefined` |
| `make clean` | Удаляет объектные файлы и `main.exe` |

Флаги компиляции: `-Wall -Wextra -Werror -std=c99`. Любое предупреждение компилятора считается ошибкой, так что код должен собираться чисто.

Запуск:

```bash
make
main.exe
```

## Пример использования

```c
#include "doubleLinkedList.h"

int main(void)
{
    List *list = list_create();

    list_push_back(list, "world");
    list_push_front(list, "hello");
    list_push_back(list, "!");
    list_insert(list, 2, "dear");

    list_print_info(list);

    list_remove(list, 1);
    list_pop_back(list);

    list_print_info(list);

    return 0;
}
```

Вывод первого `list_print_info`:

```
-------------------
[0]: hello
[1]: world
[2]: dear
[3]: !
Size: 4
```

## Известные особенности и TODO

Это учебный проект, поэтому здесь есть что улучшать:

- [ ] Добавить `list_destroy`, чтобы освобождать список целиком
- [ ] Освобождать строку (`data`) при удалении узла, сейчас память под неё не возвращается
- [ ] Копировать строку в `list_insert` и `list_set` (как это уже делают `push_*`)
- [ ] Инициализировать `next` у первого узла в `list_push_front`
- [ ] Не оставлять список в неконсистентном состоянии при ошибке `malloc` в `list_push_back`
- [ ] Добавить include guards в заголовочный файл
- [ ] Ускорить доступ по индексу: идти с головы или с хвоста, в зависимости от того, что ближе
- [ ] Использовать `const char *` для входных строк
- [ ] Написать тесты

---

<div align="center">

</div>
