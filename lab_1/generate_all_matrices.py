"""
Генерация тестовых матриц всех размеров для лабораторной работы №1.
Создаёт файлы matrixA_<size>.txt и matrixB_<size>.txt в папке data/
"""
import os
import numpy as np

SIZES = [200, 400, 800, 1200, 1600, 2000]
DATA_DIR = "data"

def generate_matrices(size, data_dir):
    """Генерация случайных матриц заданного размера."""
    np.random.seed(42 + size)  # Для воспроизводимости, но разные для каждого размера
    
    A = np.random.rand(size, size) * 100
    B = np.random.rand(size, size) * 100
    
    os.makedirs(data_dir, exist_ok=True)
    
    # Запись матрицы A
    with open(f"{data_dir}/matrixA_{size}.txt", 'w') as f:
        f.write(f"{size}\n")
        for row in A:
            f.write(" ".join(f"{x:.6f}" for x in row) + "\n")
    
    # Запись матрицы B
    with open(f"{data_dir}/matrixB_{size}.txt", 'w') as f:
        f.write(f"{size}\n")
        for row in B:
            f.write(" ".join(f"{x:.6f}" for x in row) + "\n")
    
    print(f"Матрицы {size}x{size} сгенерированы.")

def main():
    print("=" * 50)
    print("Генерация тестовых матриц")
    print("=" * 50)
    
    for size in SIZES:
        generate_matrices(size, DATA_DIR)
    
    print("\nВсе матрицы сгенерированы в папке data/")

if __name__ == "__main__":
    main()
