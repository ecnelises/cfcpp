/* cf-test
purpose = "Decompose an rvalue subrange with a move-only cursor"
clauses = ["range.subrange.access","dcl.struct.bind"]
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
  auto [it, last] = std::move(s);
  int n = *it;
  ++it;
  n += *it;
  ++it;
  return it == last ? n : 0;
}
