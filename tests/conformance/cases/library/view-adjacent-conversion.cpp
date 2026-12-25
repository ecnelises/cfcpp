/* cf-test
purpose = "A const window initializes each iterator from its mutable counterpart without requiring assignment from it."
clauses = ["range.adjacent.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;

struct Iterator {
  using iterator_category = forward_iterator_tag;
  using difference_type = ptrdiff_t;
  using value_type = int;
  const int *p{};
  Iterator() = default;
  Iterator(int *i) : p(i) {}
  Iterator &operator=(int *) = delete;
  const int &operator*() const { return *p; }
  Iterator &operator++() { ++p; return *this; }
  Iterator operator++(int) { auto old = *this; ++*this; return old; }
  bool operator==(const Iterator &) const = default;
};

struct Source : ranges::view_base {
  int *p;
  int *begin() { return p; }
  int *end() { return p + 2; }
  Iterator begin() const { return p; }
  Iterator end() const { return p + 2; }
};

int main() {
  int values[]{17, 25};
  auto v = Source{{}, values} | views::pairwise;
  auto const &c = v;
  decltype(c.begin()) i = v.begin();
  auto [x, y] = *i;
  return x + y;
}
