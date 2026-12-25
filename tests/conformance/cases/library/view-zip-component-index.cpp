/* cf-test
purpose = "Zip subscripts convert a shared offset to each iterator's own difference type before overload resolution."
clauses = ["range.zip.iterator", "range.zip.transform.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
reference_requires = { __cpp_lib_ranges_zip = 202110 }
*/
#include <ranges>
#include <utility>
using namespace std;

struct Index {
  using difference_type = int;
  using value_type = int;
  using iterator_category = random_access_iterator_tag;

  int *p{};
  int &operator*() const { return *p; }
  Index &operator++() { ++p; return *this; }
  Index operator++(int) { auto i = *this; ++*this; return i; }
  Index &operator--() { --p; return *this; }
  Index operator--(int) { auto i = *this; --*this; return i; }
  Index &operator+=(int n) { p += n; return *this; }
  Index &operator-=(int n) { p -= n; return *this; }
  int &operator[](int n) const { return p[n]; }
  int &operator[](long) const = delete;
  auto operator<=>(const Index &) const = default;
  friend int operator-(Index i, Index j) { return int(i.p - j.p); }
  friend Index operator+(Index i, int n) { return i += n; }
  friend Index operator+(int n, Index i) { return i += n; }
  friend Index operator-(Index i, int n) { return i -= n; }
};

static_assert(random_access_iterator<Index>);
int main() {
  int a[]{1, 20}, b[]{3, 22};
  auto first = ranges::subrange(Index{a}, Index{a + 2});
  auto z = views::zip(first, b);
  static_assert(same_as<ranges::range_difference_t<decltype(z)>, ptrdiff_t>);
  auto [x, y] = z[1];
  auto t = views::zip_transform([](int a, int b) { return a + b; }, first, b);
  return t[1] == x + y ? t[1] : 0;
}
