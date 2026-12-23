/* cf-test
purpose = "A bit-field update in a constexpr function produces the same runtime result."
clauses = ["class.bit","expr.const"]
mode = "run"
result = 42
*/
struct S {
  unsigned n : 6;
  unsigned k : 4;
};
constexpr int f() {
  S s{};
  s.n = 40;
  s.k++;
  ++s.n;
  return s.n + s.k;
}
static_assert(f() == 42);
int main() { return f(); }
