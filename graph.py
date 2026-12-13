import subprocess
import matplotlib.pyplot as plt
data = subprocess.run(['./benchmark.exe'], capture_output=True, text=True).stdout.split('\n')
x, y1, y2 = [], [], []
for line in data[1:]:
    if ',' in line:
        a, b, c = line.split(',')
        x.append(int(a))
        y1.append(float(b))
        y2.append(float(c))
plt.plot(x, y1, marker='o', label='сортировка выбором')
plt.plot(x, y2, marker='s', label='быстрая сортировка')
plt.xlabel('Размер')
plt.ylabel('Время (сек)')
plt.title('Сравнение сортировок')
plt.legend()
plt.grid()
plt.savefig('graph.png')
plt.show()