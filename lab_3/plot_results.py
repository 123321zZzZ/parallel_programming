import csv
from pathlib import Path

import matplotlib.pyplot as plt


DATA_FILE = Path("data/results.csv")
OUTPUT_FILE = Path("data/time_plot.png")


def read_results():
    results = {}

    with DATA_FILE.open("r", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        for row in reader:
            size = int(row["Size"])
            processes = int(row["Processes"])
            time_sec = float(row["Time_ms"]) / 1000.0
            results.setdefault(processes, []).append((size, time_sec))

    return results


def main():
    if not DATA_FILE.exists():
        raise FileNotFoundError("Run matrix_mult.exe first to create data/results.csv")

    results = read_results()

    plt.figure(figsize=(14, 7))

    for processes in sorted(results):
        points = sorted(results[processes])
        sizes = [point[0] for point in points]
        times = [point[1] for point in points]
        plt.plot(sizes, times, marker="o", linewidth=2, label=f"{processes} процесс(а)")

    plt.title("Зависимость времени выполнения от размера матрицы и количества MPI-процессов",
              fontsize=16,
              fontweight="bold")
    plt.xlabel("Размер матрицы (N)", fontsize=14, fontweight="bold")
    plt.ylabel("Время (сек)", fontsize=14, fontweight="bold")
    plt.grid(True, linestyle="--", alpha=0.35)
    plt.legend(fontsize=12)
    plt.tight_layout()

    OUTPUT_FILE.parent.mkdir(exist_ok=True)
    plt.savefig(OUTPUT_FILE, dpi=200)
    print(f"Plot saved to {OUTPUT_FILE}")


if __name__ == "__main__":
    main()
