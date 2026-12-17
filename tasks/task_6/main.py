import ctypes as ct
import csv
import math
import time
from pathlib import Path
from statistics import median

ROOT = Path(__file__).resolve().parent
dll = ct.CDLL(str(ROOT / "vector.dll"))
ptr = ct.POINTER(ct.c_double)
dll.divide.argtypes = [ptr, ptr, ct.c_size_t,
                       ct.c_double, ct.c_int]
dll.divide.restype = ct.c_double


def cpp(x, k, repeats=1):
    if not 1 <= repeats <= 2147483647:
        raise ValueError("Invalid repeat count")
    array = ct.c_double * len(x)
    src, dst = array(*x), array()
    dt = dll.divide(src, dst, len(x), k, repeats)
    if dt == -1:
        raise ZeroDivisionError("Zero divisor")
    if dt == -2:
        raise ValueError("Invalid input")
    if dt < 0:
        raise RuntimeError("Timer error")
    return list(dst), dt


def python_divide(x, k, repeats=1):
    if k == 0:
        raise ZeroDivisionError("Zero divisor")
    if not math.isfinite(k) or not 1 <= repeats <= 2147483647:
        raise ValueError("Invalid input")
    n = len(x)
    y = [0.0] * n
    start = time.time()
    for _ in range(repeats):
        for i in range(n):
            y[i] = x[i] / k
    return y, time.time() - start


def benchmark():
    x = [float(i - 1000) for i in range(2000)]
    k = 3.0
    cpp(x, k, 100)
    python_divide(x, k, 100)
    with (ROOT / "results.csv").open("w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["N", "trial", "cpp_s", "python_s"])
        print("N        C++ (s)   Python (s)    Speedup")
        for n in (10000, 50000, 100000):
            c_times, p_times = [], []
            for trial in range(1, 4):
                a, c = cpp(x, k, n)
                b, p = python_divide(x, k, n)
                if a != b or c <= 0 or p <= 0:
                    raise RuntimeError("Check results or timer")
                writer.writerow([n, trial, c, p])
                c_times.append(c)
                p_times.append(p)
            c, p = median(c_times), median(p_times)
            print(f"{n:6} {c:10.2f} {p:12.2f} {p/c:10.2f}x")


if __name__ == "__main__":
    print("Demo:", cpp([6., -3., 0., 1.5], 3.)[0])
    benchmark()
