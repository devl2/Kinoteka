# Кинотека

Консольное приложение на C++ для ведения личной базы фильмов (добавление, просмотр, фильтрация по жанру, изменение, удаление). Данные хранятся в PostgreSQL.

## Зависимости

- компилятор с поддержкой C++17 (g++ / clang++)
- CMake 3.16+
- PostgreSQL
- libpqxx (7.x и новее), pkg-config

Установка на Ubuntu / WSL:

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libpqxx-dev postgresql
```

## Сборка

```bash
cmake -S . -B build
cmake --build build
```

## Настройка подключения к БД

Параметры подключения заданы в функции `getConnectionString()` в `src/main.cpp`:

```
host=localhost port=5432 dbname=kinoteka user=postgres
```

Пароль берётся из переменной окружения:

```bash
export KINOTEKA_DB_PASSWORD=ваш_пароль
```

## Применение SQL-скрипта инициализации

Скрипт `kinoteka.sql` создаёт таблицу `movie`. Выполняется один раз:

```bash
sudo service postgresql start
sudo -u postgres createdb -E UTF8 kinoteka
sudo -u postgres psql -d kinoteka -f kinoteka.sql
```

## Запуск

```bash
./build/kinoteka
```
