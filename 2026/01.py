import math

with open("./01_input.txt") as f:
    lines = f.readlines()

# Step 1: count occurrences using map
occurrences = {}
for line in lines:
    number = int(line.strip())
    if occurrences.get(number, 0):
        occurrences[number] += 1
    else:
        occurrences[number] = 1

# Step 2: create list of pairs
sorted_list = [(k, v) for k, v in occurrences.items()]
sorted_list.sort(key=lambda x: x[1], reverse=True)
print(math.prod(x[0] for x in sorted_list[:3]))
sorted_list.reverse()
print(math.prod(x[0] for x in sorted_list[:3]))
