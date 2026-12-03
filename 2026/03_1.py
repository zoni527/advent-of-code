with open('./03_input.txt') as f:
    tree_map = f.read()

tree_lines = [x for x in tree_map.split('\n') if len(x) > 1]


rows = len(tree_lines)
cols = len(tree_lines[0])

print('Trees:', tree_map.count('#'))
print('Newtree_lines', tree_map.count('\n'))
print('Rows:', rows)
print('Cols:', cols)

squares = 0
# [y][x] indexing
for i in range(rows - 1):
    for j in range(cols - 1):
        if tree_lines[i][j] == '.':
            continue
        tree_1 = j

        print('Found first tree at', i, tree_1)

        for k in range(tree_1 + 1, cols):
            if tree_lines[i][k] == '.':
                continue
            tree_2 = k

            delta = tree_2 - tree_1
            if i + delta >= rows:
                continue
            if tree_lines[i + delta][tree_1] == '#'\
                    and tree_lines[i + delta][tree_2] == '#':
                squares += 1

print(squares)
