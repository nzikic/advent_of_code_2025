package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
)

func main() {
	banks := [][]int{}

	file, err := os.Open("out/install/day03/input")
	if err != nil {
		panic(err)
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Text()
		if line == "" {
			continue
		}

		bank := []int{}
		for _, c := range line {
			digit, err := strconv.Atoi(string(c))
			if err != nil {
				continue
			}
			bank = append(bank, digit)
		}
		banks = append(banks, bank)
	}

	if err := scanner.Err(); err != nil {
		panic(err)
	}

	calculateMaxJoltage := func(bank []int) int {
		maxJoltage := 0

		// Try all pairs (i, j) where i < j
		for i := 0; i < len(bank); i++ {
			for j := i + 1; j < len(bank); j++ {
				valI := bank[i]
				valJ := bank[j]

				// Concatenate the two digit values
				joltage := valI*10 + valJ
				if joltage > maxJoltage {
					maxJoltage = joltage
				}
			}
		}

		return maxJoltage
	}

	calculateMax12BatteryJoltage := func(bank []int) int64 {
		const k = 12
		n := len(bank)

		currentInputPos := 0
		pickedDigits := []int{}

		for resultPos := 0; resultPos < k; resultPos++ {
			remainingNeeded := k - resultPos
			searchEnd := n - remainingNeeded

			maxDigit := -1
			maxIdx := -1

			// Search for maximum digit in valid range
			for idx := currentInputPos; idx <= searchEnd; idx++ {
				if bank[idx] > maxDigit {
					maxDigit = bank[idx]
					maxIdx = idx
				}
			}

			pickedDigits = append(pickedDigits, maxDigit)
			currentInputPos = maxIdx + 1
		}

		// Fold the digits into final number
		result := int64(0)
		for _, digit := range pickedDigits {
			result = result*10 + int64(digit)
		}

		return result
	}

	totalJoltage := 0
	for _, bank := range banks {
		totalJoltage += calculateMaxJoltage(bank)
	}

	total12BatteriesJoltage := int64(0)
	for _, bank := range banks {
		total12BatteriesJoltage += calculateMax12BatteryJoltage(bank)
	}

	fmt.Printf("Total joltage: %d\n", totalJoltage)
	fmt.Printf("Total 12 battery joltage: %d\n", total12BatteriesJoltage)
}
