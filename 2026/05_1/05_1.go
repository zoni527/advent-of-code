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

	numbers := make(map[int]string)

	// First press
	for i := range len(buttons) {
		s1 := "0"

		s1 = operate(s1, buttons[i])
		num, _ := strconv.Atoi(s1)
		numbers[num] = s1

		// Second press
		for j := range len(buttons) {
			s2 := operate(s1, buttons[j])
			num, _ := strconv.Atoi(s2)
			numbers[num] = s2

			for k := range len(buttons) {
				s3 := operate(s2, buttons[k])
				num, _ := strconv.Atoi(s3)
				numbers[num] = s3
			}
		}
	}
	fmt.Printf("Numbers: %v\n", numbers)
	var sum int64 = 0
	for k := range numbers {
		sum += int64(k)
	}
	fmt.Printf("%v\n", sum)
}
