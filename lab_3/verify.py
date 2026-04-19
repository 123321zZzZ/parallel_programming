"""
Верификация результатов умножения матриц с помощью numpy.
Сравнивает результаты C++ программы с эталонным вычислением через numpy.dot()
"""
import sys
import numpy as np

DATA_DIR = "data"
SIZES = [200, 400, 800, 1200, 1600, 2000]

def read_matrix(filename):
    """Чтение матрицы из файла."""
    with open(filename, 'r') as f:
        n = int(f.readline().strip())
        matrix = []
        for _ in range(n):
            row = list(map(float, f.readline().strip().split()))
            matrix.append(row)
        return np.array(matrix)

def verify_single(size, data_dir, tolerance=1e-6):
    """Верификация для одного размера матрицы."""
    try:
        # Чтение исходных матриц и результата
        A = read_matrix(f"{data_dir}/matrixA_{size}.txt")
        B = read_matrix(f"{data_dir}/matrixB_{size}.txt")
        C_result = read_matrix(f"{data_dir}/result_{size}.txt")
        
        # Эталонное умножение через numpy
        C_expected = np.dot(A, B)
        
        # Сравнение
        max_error = np.max(np.abs(C_result - C_expected))
        
        if np.allclose(C_result, C_expected, rtol=tolerance, atol=tolerance):
            print(f"  {size}x{size}: ✓ Верификация пройдена (ошибка: {max_error:.2e})")
            return True
        else:
            print(f"  {size}x{size}: ✗ Ошибка верификации (ошибка: {max_error:.2e})")
            return False
    except FileNotFoundError as e:
        print(f"  {size}x{size}: ✗ Файл не найден ({e})")
        return False

def verify_all(data_dir=DATA_DIR):
    """Верификация всех результатов."""
    print("=" * 50)
    print("Верификация результатов через numpy")
    print("=" * 50)
    
    passed = 0
    total = len(SIZES)
    
    for size in SIZES:
        if verify_single(size, data_dir):
            passed += 1
    
    print("-" * 50)
    print(f"Пройдено: {passed}/{total}")
    
    return passed == total

if __name__ == "__main__":
    if len(sys.argv) > 1:
        # Режим проверки одного файла
        result_file = sys.argv[1]
        size = int(sys.argv[2]) if len(sys.argv) > 2 else 200
        
        A = read_matrix(f"{DATA_DIR}/matrixA_{size}.txt")
        B = read_matrix(f"{DATA_DIR}/matrixB_{size}.txt")
        C_result = read_matrix(result_file)
        C_expected = np.dot(A, B)
        
        max_error = np.max(np.abs(C_result - C_expected))
        print(f"Максимальное отклонение: {max_error:.2e}")
        
        if np.allclose(C_result, C_expected):
            print("Верификация пройдена!")
            sys.exit(0)
        else:
            print("Верификация не пройдена!")
            sys.exit(1)
    else:
        # Режим проверки всех результатов
        success = verify_all()
        sys.exit(0 if success else 1)
