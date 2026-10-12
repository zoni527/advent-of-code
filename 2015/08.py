#!/bin/env python3

import re

"""
Objective: go through the whole input, count how many characters there are in
total, and then count how many characters would get removed if escapes were
only one character or added if existing special characters would get escaped

Approaches:
1. go character by character, check for specific cases and move
index forward
2. Substitute matching patterns, calculate length

Observation: each line is double quoted, so they can just be removed
Go for a more Pythonic approach
"""


def main():
    with open('./08_input.txt', mode='r', encoding='utf-8') as f:
        input_raw = f.read()

    total_characters_raw = 0
    total_characters_sub = 0
    total_characters_add = 0
    for line in input_raw.split('\n'):
        if line == '\n' or len(line.strip()) == 0:
            continue
        print(line)
        total_characters_raw += len(line)
        copy = line[:]
        line = line[1:-1]
        line = line.replace('\\"', 'Q').replace('\\\\', 'S')
        line = re.sub(r'\\x[0-9a-f]{2}', 'X', line)
        print(line)

        copy = copy.replace('\\', '\\\\').replace('"', '\\"')
        copy = '"' + copy + '"'
        print(copy)

        total_characters_sub += len(line)
        total_characters_add += len(copy)

    res1 = total_characters_raw - total_characters_sub
    res2 = total_characters_add - total_characters_raw
    print(f'{total_characters_raw} - {total_characters_sub} = {res1}')
    print(f'{total_characters_add} - {total_characters_raw} = {res2}')


if __name__ == '__main__':
    main()
