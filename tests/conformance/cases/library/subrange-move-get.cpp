/* cf-test
purpose = "Retrieve an end independently of a move-only beginning"
clauses = ["range.subrange.access"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct It {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int *p;
  It() = default;
  explicit It(int *x) : p(x) {}
  It(const It &) = delete;
  It &operator=(const It &) = delete;
  It(It &&) = default;
  It &operator=(It &&) = default;
  It &operator++() {
    ++p;
    return *this;
  }
  void operator++(int) { ++p; }
  int &operator*() const { return *p; }
  friend bool operator==(const It &i, int *e) { return i.p == e; }
};
int main() {
  int a[]{40, 2};
  r::subrange s(It{a}, a + 2);
  auto n = std::get<1>(s) - a;
  auto it = std::get<0>(std::move(s));
  return *it + n;
}
