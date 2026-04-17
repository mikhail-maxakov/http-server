# HTTP-сервер на C++

Простой HTTP-сервер на C++ с использованием сокетов POSIX.

## Возможности

- GET-запросы
- Статические файлы (HTML, CSS, JS)
- Ответы 200, 404, 405

## Сборка и запуск

```bash
g++ -std=c++17 main.cpp -o http_server
./http_server