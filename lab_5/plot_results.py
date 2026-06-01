"""
Построение графика времени MPI по результатам из results.txt.
Группирует точки по количеству процессов и строит зависимость времени
выполнения от размера матрицы.

Ожидаемый формат строки в results.txt:
    N=200 processes=8 time=0.0142817 seconds
"""
import re
from pathlib import Path

import matplotlib.pyplot as plt


STATS_FILE = Path("results.txt")
OUTPUT_FILE = Path("time_plot.png")


def parse_stats():
    pattern = re.compile(
        r"N\s*=\s*(\d+)\s+processes\s*=\s*(\d+)\s+time\s*=\s*([\d.]+)"
    )

    results = {}
    with STATS_FILE.open("r", encoding="utf-8") as f:
        for line in f:
            m = pattern.search(line)
            if not m:
                continue
            n, procs, time_sec = int(m.group(1)), int(m.group(2)), float(m.group(3))
            results.setdefault(procs, []).append((n, time_sec))

    return results


def main():
    if not STATS_FILE.exists():
        raise FileNotFoundError(f"{STATS_FILE} не найден.")

    results = parse_stats()

    plt.figure(figsize=(14, 7))

    for procs in sorted(results):
        points = sorted(results[procs])
        sizes = [p[0] for p in points]
        times = [p[1] for p in points]
        plt.plot(sizes, times, marker="o", linewidth=2,
                 label=f"{procs} процесс(а)")

    plt.title("Зависимость времени выполнения от размера матрицы и числа MPI-процессов\n(суперкомпьютер «Сергей Королёв», Intel MPI)",
              fontsize=14, fontweight="bold")
    plt.xlabel("Размер матрицы (N)", fontsize=13, fontweight="bold")
    plt.ylabel("Время (сек)", fontsize=13, fontweight="bold")
    plt.grid(True, linestyle="--", alpha=0.35)
    plt.legend(fontsize=12)
    plt.tight_layout()

    plt.savefig(OUTPUT_FILE, dpi=200)
    print(f"График сохранён: {OUTPUT_FILE}")


if __name__ == "__main__":
    main()
