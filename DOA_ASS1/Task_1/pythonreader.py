import re
import csv

# Updated regex: captures method, n, g, sortingOps, distanceOps, iters
pattern = re.compile(
    r'method\s+([BC]),\s+n=(\d+)\s+g=(\d+),\s+sortingOps=(\d+),\s+distanceOps=(\d+),\s+iters=(\d+)'
)

input_file = "mystats.txt"
output_csv = "mystats_new.csv"

with open(input_file, "r") as f:
    lines = f.readlines()

with open(output_csv, "w", newline='') as csvfile:
    writer = csv.writer(csvfile)

    # Add 'SortingOps' to the header
    writer.writerow(["Method", "n", "Groups", "SortingOps", "DistanceOps", "Iters"])

    for line in lines:
        line = line.strip()
        match = pattern.search(line)
        if match:
            method      = match.group(1)
            n_val       = match.group(2)
            groups      = match.group(3)
            sorting_ops = match.group(4)
            dist_ops    = match.group(5)
            iters       = match.group(6)

            writer.writerow([method, n_val, groups, sorting_ops, dist_ops, iters])

print(f"✅ Successfully created {output_csv} with all extracted data!")
