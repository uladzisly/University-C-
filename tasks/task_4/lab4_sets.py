LIMIT = 0   # искомые элементы должны быть меньше LIMIT


def read_set(name):
    """Читает количество и элементы множества; при ошибке - None."""
    try:
        n = int(input(f"Множество {name} (количество и элементы): "))
        if n < 0:
            return None
        values = list(map(int, input().split())) if n > 0 else []
    except ValueError:
        return None
    return set(values)   # повторы отбрасываются автоматически


def only_in_b_negative(a, b):
    """Элементы, которые есть только в B и меньше LIMIT."""
    result = set()
    for x in b:
        if x < LIMIT and x not in a:
            result.add(x)
    return result


def format_set(s):
    """Строка для вывода: элементы по возрастанию или «Пустое множество»."""
    if not s:
        return "Пустое множество"
    return " ".join(map(str, sorted(s)))


def main():
    a = read_set("A")
    b = read_set("B")
    if a is None or b is None:
        print("Ошибка ввода")
        return
    print("Результат:", format_set(only_in_b_negative(a, b)))


if __name__ == "__main__":
    main()
