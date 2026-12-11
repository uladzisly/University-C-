N = 5   # размер массивов A и B


def count_less(arr, t):
    """Возвращает количество элементов списка arr, меньших t."""
    count = 0
    for x in arr:
        if x < t:
            count += 1
    return count


def choose_first(count_a, count_b):
    """True, если первым нужно выводить A (при равенстве тоже A)."""
    return count_a >= count_b


def read_array(name, n):
    """Читает n целых чисел одной строкой; при ошибке возвращает None."""
    try:
        text = input(f"Введите {n} элементов массива {name}: ")
        values = list(map(int, text.split()))
    except ValueError:
        return None
    return values if len(values) == n else None


def print_array(name, arr):
    print(name + ":", *arr)


def main():
    a = read_array("A", N)
    b = read_array("B", N)
    if a is None or b is None:
        print("Ошибка ввода")
        return
    try:
        t = int(input("Введите t: "))
    except ValueError:
        print("Ошибка ввода")
        return

    count_a = count_less(a, t)
    count_b = count_less(b, t)
    print(f"Элементов, меньших t: A = {count_a}, B = {count_b}")

    if choose_first(count_a, count_b):
        print_array("A", a)
        print_array("B", b)
    else:
        print_array("B", b)
        print_array("A", a)


if __name__ == "__main__":
    main()
