/* cf-test
purpose = "Recover shared bases in constant evaluation when an arm's nominal layout and its most-derived layout differ."
clauses = ["class.mi", "expr.const", "conv.ptr"]
years = [26]
mode = "run"
result = 42
*/
struct Empty {};
struct Root {
  int n;
};
struct Arm : virtual Empty, virtual Root {
  int a;
};
// The order of the two shared bases differs in the complete objects.
struct Reversed : virtual Root, Arm {
  int b;
};
struct Split : virtual Empty, virtual Arm {
  int c;
};
constexpr int test() {
  Reversed d{};
  Arm *a = &d;
  Root *r = a;
  Empty *e = a;
  if (r != static_cast<Root *>(&d) || e != static_cast<Empty *>(&d))
    return 1;
  r->n = 22;
  a->a = 20;
  if (e + 1 - e != 1)
    return 2;
  return d.n + d.a;
}
static_assert(test() == 42);
int main() { return test(); }
