/* cf-test
purpose = "Bind reference results and use members declared later, through direct and indirect calls."
clauses = ["dcl.contract.func", "dcl.contract.res", "class.mem.general", "expr.call"]
mode = "run"
result = 42
years = [26]
*/
constexpr auto f(int n) pre(n > 0) post(r : r > 0) { return n; }
struct X {
  constexpr int read() pre(x > 0) post(r : r == this->x) { return x; }
  int x;
  constexpr int &ref() post(r : &r == &x) { return x; }
  constexpr int plus(const int n) const pre(n >= 0);
};
constexpr int X::plus(const int v) const pre(v >= 0) { return x + v; }
static_assert(X{42}.read() == 42);
int main() {
  X s{41};
  s.ref()++;
  auto p = &X::read;
  return s.plus(f((s.*p)()) - 42);
}
