from collections import defaultdict
from pathlib import Path

lines = Path('06_input.txt').read_text().splitlines()

edges = defaultdict(set)
for line in lines:
    node, neighbours = line.split('-')
    for n in neighbours.split(','):
        edges[node].add(n)
        edges[n].add(node)

corner = next(k for k, v in edges.items() if len(v) == 2)

side = [corner]
prev = corner
cur = next(iter(edges[corner]))
side.append(cur)
while (len(edges[cur]) != 2):
    prev, cur = cur, next(
        n for n in edges[cur]
        if n != prev and len(edges[n]) < 4
    )
    side.append(cur)

target_distance = len(side) // 2
middle = side[target_distance]
path = [middle]
prev = middle
cur = next(
    n for n in edges[middle]
    if n != prev and len(edges[n]) == 4
)
path.append(cur)
for _ in range(target_distance - 1):
    prev, cur = cur, next(
        n for n in edges[cur]
        if n != prev and edges[n] & edges[prev] == {cur}
    )
    path.append(cur)

print(path[-1])
