/* cf-test
purpose = "Transfer a noncopyable value without changing its lifetime."
clauses = ["container.node.observers","container.node.dtor"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
struct X {
  int n;
  static inline int live;
  X(int i) : n(i) { ++live; }
  X(const X &) = delete;
  ~X() { --live; }
  bool operator<(const X &b) const { return n < b.n; }
};
int main() {
  {
    std::set<X> s;
    s.emplace(42);
    auto h = s.extract(s.begin());
    if (!s.empty() || X::live != 1)
      return 1;
    h.value().n += 1;
    auto r = s.insert(std::move(h));
    if (!r.inserted || r.position->n != 43)
      return 2;
  }
  return X::live ? 3 : 42;
}
