package main

import (
	"fmt"
	"strconv"
	"strings"
)

func operate(screen string, button string) string {
	switch {
	case button[0] == '*':
		s, _ := strconv.Atoi(screen)
		b, _ := strconv.Atoi(button[1:])
		return strconv.Itoa(s * b)
	case button[0] == '/':
		s, _ := strconv.Atoi(screen)
		b, _ := strconv.Atoi(button[1:])
		ret := strconv.Itoa(s / b)
		return ret
	case strings.Contains(button, "->"):
		left, right, _ := strings.Cut(button, "->")
		return strings.ReplaceAll(screen, left, right)
	case button == "oct":
		num, _ := strconv.Atoi(screen)
		return fmt.Sprintf("%o", num)
	case button == "bksp":
		if len(screen) == 1 {
			return "0"
		}
		return screen[:len(screen)-1]
	default: // appending
		if screen == "0" {
			return button
		}
		return screen + button
	}
}

func main() {
	buttons := strings.Split("[1->9] [oct] [*9] [3] [0->9] [bksp] [/2] [*8] [7]", " ")

	for i := range len(buttons) {
		buttons[i] = buttons[i][1 : len(buttons[i])-1]
	}

	seen := make(map[string]bool)

	queue := []string{"0"}

	for len(queue) > 0 {
		cur := queue[0]
		queue = queue[1:]
		for _, b := range buttons {
			res := operate(cur, b)
			if len(res) > 4 {
				continue
			}
			if !seen[res] {
				seen[res] = true
				queue = append(queue, res)
			}
		}
	}
	var sum int64 = 0
	for k := range seen {
		num, _ := strconv.Atoi(k)
		sum += int64(num)
	}
	fmt.Printf("%v\n", sum)
}
