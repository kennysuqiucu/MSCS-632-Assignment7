"""
stats.py - Object-oriented statistics calculator (mean, median, mode, range)
MSCS-632 Advanced Programming Languages

Run: python3 stats.py                    (uses the built-in sample list)
     python3 stats.py 4 8 15 16 23 42 8
"""
import sys


class StatisticsCalculator:
    """Holds a list of integers and provides methods for basic statistics."""

    def __init__(self, numbers):
        if not numbers:
            raise ValueError("The list of numbers cannot be empty.")
        self._numbers = list(numbers)

    @property
    def numbers(self):
        return list(self._numbers)

    def sorted_numbers(self):
        return sorted(self._numbers)

    def mean(self):
        return sum(self._numbers) / len(self._numbers)

    def median(self):
        values = self.sorted_numbers()
        n = len(values)
        middle = n // 2
        if n % 2 == 0:
            return (values[middle - 1] + values[middle]) / 2
        return float(values[middle])

    def frequencies(self):
        """Count each value using a dictionary."""
        counts = {}
        for value in self._numbers:
            counts[value] = counts.get(value, 0) + 1
        return counts

    def mode(self):
        """Return every value that shares the highest count, plus that count."""
        counts = self.frequencies()
        highest = max(counts.values())
        modes = sorted(value for value, count in counts.items() if count == highest)
        return modes, highest

    def range(self):
        """Extra feature: difference between the largest and smallest value."""
        return max(self._numbers) - min(self._numbers)

    def report(self):
        modes, count = self.mode()
        times = "time" if count == 1 else "times"
        lines = [
            "=== Statistics Calculator (Python - Object-Oriented) ===",
            f"Input:  {self._numbers}",
            f"Sorted: {self.sorted_numbers()}",
            f"Count:  {len(self._numbers)}",
            f"Mean:   {self.mean():.2f}",
            f"Median: {self.median():.2f}",
            f"Mode:   {modes}",
            f"        (appears {count} {times})",
            f"Range:  {self.range()}",
        ]
        return "\n".join(lines)


def main():
    sample = [4, 8, 15, 16, 23, 42, 8, 15, 8]
    if len(sys.argv) > 1:
        numbers = [int(arg) for arg in sys.argv[1:]]
    else:
        numbers = sample
    calculator = StatisticsCalculator(numbers)
    print(calculator.report())


if __name__ == "__main__":
    main()
