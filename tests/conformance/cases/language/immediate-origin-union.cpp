/* cf-test
purpose = "Retain the active union alternative along with the identity of a referenced field."
clauses = ["expr.const", "expr.add", "class.union"]
mode = "run"
result = 42
*/
struct S {
  int a;
  int b;
};
union U {
  int i;
  S s;
};
constexpr U u{.s = {39, 3}};
constexpr const int *n = &u.s.a;
consteval const int &get() { return u.s.a; }
int main() { return &get() - n == 0 ? get() + u.s.b : 1; }
