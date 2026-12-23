/* cf-test
purpose = "Exchange proxy references by moving the value between iterators"
clauses = ["iterator.cust.swap","iterator.concept.writable","alg.req.ind.move"]
mode = "run"
result = 42
hosted = false
*/
#include <iterator>
struct Proxy {
  int *p;
  operator int() const { return *p; }
  const Proxy &operator=(const Proxy &other) const {
    *p = *other.p;
    return *this;
  }
  const Proxy &operator=(int n) const {
    *p = n;
    return *this;
  }
};
struct I {
  using value_type = int;
  int *p;
  Proxy operator*() const { return {p}; }
};
static_assert(std::indirectly_readable<I>);
static_assert(std::indirectly_writable<I, int>);
static_assert(std::indirectly_swappable<I>);
int main() {
  int a = 1, b = 42;
  std::ranges::iter_swap(I{&a}, I{&b});
  return b == 1 ? a : 0;
}
