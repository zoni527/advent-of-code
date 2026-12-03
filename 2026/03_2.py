with open('./03_input.txt') as f:
    tree_map = f.read()

tree_lines = [x for x in tree_map.split('\n') if len(x) > 1]

rows = len(tree_lines)
cols = len(tree_lines[0])
treees = tree_map.replace('\n', '').strip()

print('Trees:', tree_map.count('#'))
print('Newlines', tree_map.count('\n'))
print('Rows:', rows)
print('Cols:', cols)

squares = 0

# Loop through the whole map, except the last row to find the first corner
for i in range(len(treees) - cols):
    if (treees[i] == '.'):
        continue

    y = i // cols
    x = i % cols

    corner_1 = (y, x)

    for j in range(i + 1, len(treees)):
        if (treees[j] == '.'):
            continue

        y = j // cols
        x = j % cols

        # Prevent over rotation to not have duplicates
        if (x <= corner_1[1]):
            continue

        corner_2 = (y, x)

        dy = corner_2[0] - corner_1[0]
        dx = corner_2[1] - corner_1[1]

        y = corner_2[0]
        x = corner_2[1]

        corner_3 = (y + dx, x - dy)
        if (corner_3[0] >= rows or corner_3[1] < 0):
            continue

        y = corner_3[0]
        x = corner_3[1]

        corner_4 = (y - dy, x - dx)
        if (corner_4[0] < 0 or corner_4[1] < 0):
            continue

        u = corner_3[0] * cols + corner_3[1]
        v = corner_4[0] * cols + corner_4[1]

        if (treees[u] == '#' and treees[v] == '#'):
            squares += 1

print(squares)
