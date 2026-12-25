/* cf-test
purpose = "All pairs of positions agree about distance and indexing for complete and partial strides on short ranges."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
#include <span>
int main() {
  int data[11]{};
  for (int i = 0; i < 11; ++i) data[i] = i;
  for (int n = 0; n <= 11; ++n) {
    for (int width = 1; width <= 13; ++width) {
      auto v = std::span<int>(data, n) | std::views::stride(width);
      int count = (n + width - 1) / width;
      if (v.size() != count) return 1;
      auto a = v.begin(), z = v.end();
      for (int i = 0; i <= count; ++i) {
        auto it = a + i;
        if (it != z - (count - i)) return 2;
        auto other = a;
        for (int j = 0; j <= count; ++j) {
          if (j) ++other;
          if (it - other != i - j) return 3;
          if (j < count) {
            if (it[j - i] != j * width) return 4;
          } else if (it + (j - i) != other) return 5;
        }
      }
    }
  }
  return 42;
}
