/* cf-test
purpose = "Query size before beginning a single pass through the source"
clauses = ["range.sized","range.subrange.ctor"]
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
struct R {
  int *p;
  bool consumed = false;
  It begin() {
    consumed = true;
    return It(p);
  }
  int *end() { return p + 2; }
  unsigned size() { return consumed ? 1 : 2; }
};
int main() {
  int a[]{40, 2};
  R r{a};
  std::ranges::subrange s(r);
  auto n = s.size();
  auto it = s.begin();
  return *it + n;
}
