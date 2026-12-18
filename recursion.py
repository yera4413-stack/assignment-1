import sys

# Each recursive call, including a base case, is counted.
calls = 0
sys.setrecursionlimit(5000)


def digit_sum(n, base):
    global calls
    calls += 1
    if n < base:
        return n
    return n % base + digit_sum(n // base, base)


def array_max(values, index):
    global calls
    calls += 1
    if not values:
        raise ValueError("The array must not be empty.")
    if index == len(values) - 1:
        return values[index]
    return max(values[index], array_max(values, index + 1))


def power_slow(a, n, m):
    global calls
    calls += 1
    if n == 0:
        return 1 % m
    return (a * power_slow(a, n - 1, m)) % m


def power_fast(a, n, m):
    global calls
    calls += 1
    if n == 0:
        return 1 % m
    half = power_fast(a, n // 2, m)
    result = half * half % m
    return result * a % m if n % 2 else result


def sequence(n, p, q):
    global calls
    calls += 1
    if n == 0:
        return p
    if n == 1:
        return q
    return sequence(n - 1, p, q) + sequence(n - 2, p, q)


def hanoi(n, source, spare, target):
    global calls
    calls += 1
    if n == 0:
        return 0
    moves = hanoi(n - 1, source, target, spare)
    print(f"disk {n}: {source} -> {target}")
    moves += 1
    moves += hanoi(n - 1, spare, source, target)
    return moves


def strings_without_bb(n, prefix=""):
    global calls
    calls += 1
    if n == 0:
        print(prefix)
        return 1
    count = strings_without_bb(n - 1, prefix + "a")
    if not prefix.endswith("b"):
        count += strings_without_bb(n - 1, prefix + "b")
    return count


# The driver runs the demonstrations. All solution functions above are recursive.
if __name__ == "__main__" and "--interactive" not in sys.argv:
    x = int(sys.argv[1]) if len(sys.argv) > 1 else 2249
    if not 0 <= x <= 9999 or x % 10 != 9:
        raise SystemExit("This solution is for variant 9. Use a 0..9999 value ending in 9.")
    v = x % 10
    print(f"x={x}, v={v}")

    print("\n1. Digit sums")
    calls = 0
    print("base 10:", digit_sum(x, 10), "calls:", calls)
    calls = 0
    print("base 2:", digit_sum(x, 2), "calls:", calls)

    print("\n2. Array maximum")
    values = [3, -7, 12, 5, 12, 0]
    calls = 0
    print("array:", values, "max:", array_max(values, 0), "calls:", calls)

    print("\n3. Modular powers")
    calls = 0
    print(f"3^{x} mod 1000:", power_fast(3, x, 1000), "calls:", calls)
    for exponent in (10, 100, 1000):
        calls = 0
        value = power_slow(3, exponent, 1000)
        slow_calls = calls
        calls = 0
        fast_value = power_fast(3, exponent, 1000)
        print(f"n={exponent}: value={value}, slow={slow_calls}, fast={calls}")
        assert value == fast_value

    print("\n4. Sequence")
    for p, q in ((0, 1), (2, 5)):
        calls = 0
        print(f"G(20), p={p}, q={q}:", sequence(20, p, q), "calls:", calls)
    for n in (5, 10, 15, 20):
        calls = 0
        sequence(n, 0, 1)
        print(f"n={n}: calls={calls}")

    print("\n5. Hand trace only: see report.")

    print("\n6. Hanoi, n=4")
    calls = 0
    moves = hanoi(4, "A", "B", "C")
    print("moves:", moves, "calls:", calls)

    print("\n7. Strings without bb")
    for n in (3, 4, 5):
        print(f"n={n}")
        calls = 0
        total = strings_without_bb(n)
        print("strings:", total, "calls:", calls)

if __name__ == "__main__" and "--interactive" in sys.argv:
    print("Tasks: 1 digits, 2 max, 3 powers, 4 sequence, 6 Hanoi, 7 strings")
    task = input("Task: ").strip()
    calls = 0
    try:
        if task == "1":
            n, base = map(int, input("n base: ").split())
            if n < 0 or base < 2:
                raise ValueError("Require n >= 0 and base >= 2.")
            print("result:", digit_sum(n, base))
        elif task == "2":
            values = list(map(int, input("Array elements: ").split()))
            print("result:", array_max(values, 0))
        elif task == "3":
            a, n, m = map(int, input("a n m: ").split())
            if n < 0 or m <= 0:
                raise ValueError("Require n >= 0 and m > 0.")
            print("slow:", power_slow(a, n, m), "calls:", calls)
            calls = 0
            print("fast:", power_fast(a, n, m))
        elif task == "4":
            p, q, n = map(int, input("p q n: ").split())
            if n < 0:
                raise ValueError("Require n >= 0.")
            print("result:", sequence(n, p, q))
        elif task == "6":
            n = int(input("Number of disks: "))
            if n < 0:
                raise ValueError("Require n >= 0.")
            print("moves:", hanoi(n, "A", "B", "C"))
        elif task == "7":
            n = int(input("Length: "))
            if n < 0:
                raise ValueError("Require n >= 0.")
            print("strings:", strings_without_bb(n))
        else:
            print("Task 5 is traced by hand. Choose 1, 2, 3, 4, 6 or 7.")
        print("calls:", calls)
    except (ValueError, RecursionError) as error:
        print("Input or recursion limit error:", error)
