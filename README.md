Проект моделирует сетевой трафик по двум моделям: равномерной и пуассоновской.  
C++ часть генерирует CSV с временами и размерами пакетов.  
Python часть анализирует данные и строит графики.

- Консоль bash
- GCC, CMake
- Python 3 с библиотеками: `pandas`, `matplotlib`, `numpy`

Сборка:
cd cpp
mkdir -p build && cd build
cmake ..
make
cp traffic_model ../..

Использование файла с параметрами:
./traffic_model params.txt > output.csv

Использование python:
python3 analyzis.py output.csv <model_name> <simulation_time>
