import re

from pathlib import Path
from collections import defaultdict

instructions = Path('./07_input.txt').read_text().splitlines()

information = {}
dependencies = defaultdict(list)
for line in instructions:
    k, v = line.split(' is ')
    information[k.strip()] = v.strip()
    ids = re.findall(r'[A-Z]+', v)
    dependencies[k] = ids

shovel_dependency_queue = dependencies['SHOVEL']
unexplored = len(shovel_dependency_queue)
while unexplored:
    to_explore = shovel_dependency_queue[-unexplored:]
    for te in to_explore:
        deps = dependencies[te]
        unexplored -= 1
        shovel_dependency_queue.extend(deps)
        unexplored += len(deps)

print(shovel_dependency_queue)
shovel_dependency_queue.reverse()
shovel_dependency_queue.append('SHOVEL')

locations = {}
for e in shovel_dependency_queue:
    if 'at' in information[e]:
        x, y = map(int, information[e].strip('at ').split(','))
        locations[e] = [x, y]
    elif 'from' in information[e]:
        nums, id = information[e].split(' from ')
        dx, dy = map(int, nums.split(','))
        x, y = locations[id]
        locations[e] = [x + dx, y + dy]
    elif 'between' in information[e]:
        id1, id2 = information[e].strip('between ').split(' and ')
        x1, y1 = locations[id1]
        x2, y2 = locations[id2]
        locations[e] = [(x1 + x2) // 2, (y1 + y2) // 2]

print(locations['SHOVEL'])
