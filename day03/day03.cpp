#include <cstdio>
#include <vector>

int main() {
  // Use C-style I/O for maximum speed
  FILE* input = fopen("out/install/day03/input", "r");
  if (!input) return 1;

  std::vector<std::vector<int>> banks;
  banks.reserve(200);

  char buffer[1024];
  while (fgets(buffer, sizeof(buffer), input)) {
    std::vector<int> bank;
    for (char* p = buffer; *p && *p != '\n'; ++p) {
      if (*p >= '0' && *p <= '9') {
        bank.push_back(*p - '0');
      }
    }
    if (!bank.empty()) {
      banks.push_back(std::move(bank));
    }
  }
  fclose(input);

  int total_joltage = 0;
  long long total_12_batteries_joltage = 0;

  // Process all banks in a single loop
  for (const auto& bank : banks) {
    const int n = bank.size();

    // Part 1: Calculate max joltage (2-digit number)
    int max_joltage = 0;
    for (int i = 0; i < n - 1; ++i) {
      const int val_i = bank[i];
      const int base = val_i * 10;
      for (int j = i + 1; j < n; ++j) {
        int joltage = base + bank[j];
        if (joltage > max_joltage) {
          max_joltage = joltage;
        }
      }
    }
    total_joltage += max_joltage;

    // Part 2: Calculate max 12-digit battery joltage
    const int k = 12;
    int current_input_pos = 0;
    long long result = 0;

    for (int result_pos = 0; result_pos < k; ++result_pos) {
      int remaining_needed = k - result_pos;
      int search_end = n - remaining_needed;

      int max_digit = -1;
      int max_idx = -1;

      for (int idx = current_input_pos; idx <= search_end; ++idx) {
        int digit = bank[idx];
        if (digit > max_digit) {
          max_digit = digit;
          max_idx = idx;
        }
      }

      result = result * 10 + max_digit;
      current_input_pos = max_idx + 1;
    }
    total_12_batteries_joltage += result;
  }

  printf("Total joltage: %d\n", total_joltage);
  printf("Total 12 battery joltage: %lld\n", total_12_batteries_joltage);

  return 0;
}
