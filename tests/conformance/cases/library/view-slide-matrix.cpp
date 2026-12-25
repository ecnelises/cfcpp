/* cf-test
purpose = "Compute every complete window in short ranges and verify all its positions."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_slide = 202202 }
*/
#include <ranges>
#include <span>
int main() {
  int data[9]{};
  for (int i = 0; i < 9; ++i) data[i] = i;
  for (int n = 0; n <= 9; ++n) {
    for (int w = 1; w <= 11; ++w) {
      auto v = std::span<int>(data,n) | std::views::slide(w);
      int count = n < w ? 0 : n - w + 1;
      if (v.size() != count || v.end() - v.begin() != count) return 1;
      for (int i = 0; i < count; ++i) {
        auto row = v[i];
        if (row.size() != w || row.data() != data + i) return 2;
        for (int j = 0; j < w; ++j)
          if (row[j] != i + j) return 3;
      }
    }
  }
  return 42;
}
