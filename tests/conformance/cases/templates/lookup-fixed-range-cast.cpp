/* cf-test
purpose = "A cast to a fixed class reference can remove type dependence."
clauses = ["stmt.ranged", "expr.static.cast"]
mode = "run"
result = 42
*/
namespace lib {
struct R {
  int a[2];
};
int old[2] = {19, 23};
int recent[2] = {1, 2};
constexpr const int *begin(const R &) { return old; }
constexpr const int *end(const R &) { return old + 2; }
} // namespace lib
template<class T> int f(T &r) {
  int s = 0;
  for (int x : static_cast<lib::R &>(r))
    s += x;
  return s;
}
namespace lib {
int *begin(R &) { return recent; }
int *end(R &) { return recent + 2; }
} // namespace lib
int main() {
  lib::R r{};
  return f(r) == 42 ? 42 : 1;
}
