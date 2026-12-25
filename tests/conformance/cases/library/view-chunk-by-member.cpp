/* cf-test
purpose = "A pointer to a member function can compare neighbouring objects."
clauses = ["range.chunk.by.overview", "range.chunk.by.iter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_chunk_by = 202202 }
*/
#include <ranges>
int main() {
  struct Item {
    int value;
    bool before(const Item &other) const { return value < other.value; }
  };
  Item a[]{{20}, {22}, {1}};
  auto v = std::views::chunk_by(a, &Item::before);
  auto first = *v.begin();
  return first.front().value + first.back().value;
}
