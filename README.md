# Лабораторная работа №2 — Особенности C++11 (auto, lambda, tuple)

**Дисциплина:** Программирование на C++  
**Цель:** получить навыки работы с автоматическим выводом типов, кортежами, лямбда-функциями.

## Программа

Читает TSV-файл с IP-адресами, сортирует в обратном лексикографическом порядке, печатает 4 списка:
1. Все адреса
2. С первым байтом = 1
3. С первым = 46, вторым = 70
4. С любым байтом = 46

## Сборка

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
cat ip_filter.tsv | ./build/ip_filter