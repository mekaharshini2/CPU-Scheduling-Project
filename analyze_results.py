
import re
import csv
import os
import matplotlib.pyplot as plt

algorithms = ["SJF", "SRTF", "HRRN", "AARS"]
metrics = ["AWT", "ATAT", "ART", "Switches"]

os.makedirs("graphs", exist_ok=True)
os.makedirs("results", exist_ok=True)

all_results = []

# Read results from all five test cases
for test_no in range(1, 6):

    filename = f"results/test{test_no}_results.txt"

    if not os.path.exists(filename):
        print("Missing file:", filename)
        continue

    with open(filename, "r") as file:
        content = file.read()

    # Extract final comparison table
    pattern = (
        r"^(SJF|SRTF|HRRN|AARS)\s+"
        r"([0-9.]+)\s+"
        r"([0-9.]+)\s+"
        r"([0-9.]+)\s+"
        r"([0-9]+)\s*$"
    )

    matches = re.findall(pattern, content, re.MULTILINE)

    found = {row[0] for row in matches}

    if len(matches) != 4 or found != set(algorithms):
        print("Could not extract all four algorithms from", filename)
        print("Please inspect the final comparison table.")
        continue

    for row in matches:
        algorithm, awt, atat, art, switches = row

        all_results.append({
            "Test": f"Test {test_no}",
            "Algorithm": algorithm,
            "AWT": float(awt),
            "ATAT": float(atat),
            "ART": float(art),
            "Switches": int(switches)
        })

# Stop if the results are incomplete
if len(all_results) != 20:
    print("Expected 20 result rows, but found:", len(all_results))
    print("Check the five result files before generating final graphs.")
    raise SystemExit(1)

# Save CSV file
csv_file = "results/all_test_results.csv"

with open(csv_file, "w", newline="") as file:
    writer = csv.DictWriter(
        file,
        fieldnames=[
            "Test", "Algorithm", "AWT",
            "ATAT", "ART", "Switches"
        ]
    )

    writer.writeheader()
    writer.writerows(all_results)

print("\nAll five test cases processed successfully!")
print("Total result rows:", len(all_results))
print("CSV saved:", csv_file)

# Generate one graph for each metric
for metric in metrics:

    plt.figure(figsize=(10, 6))

    for algorithm in algorithms:

        values = []

        for test_no in range(1, 6):

            matching = [
                row for row in all_results
                if row["Test"] == f"Test {test_no}"
                and row["Algorithm"] == algorithm
            ]

            values.append(matching[0][metric])

        plt.plot(
            range(1, 6),
            values,
            marker="o",
            linewidth=2,
            label=algorithm
        )

    plt.title(f"{metric} Comparison Across Five Test Cases")
    plt.xlabel("Test Case")
    plt.ylabel(metric)
    plt.xticks(range(1, 6))
    plt.grid(True)
    plt.legend()
    plt.tight_layout()

    output = f"graphs/{metric.lower()}_comparison.png"

    plt.savefig(output, dpi=300)
    plt.close()

    print("Graph saved:", output)

print("\nPerformance analysis completed!")
