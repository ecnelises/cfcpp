/* cf-test
purpose = "A single braced argument can supply the implicit copy or move constructor before aggregate element initialization."
clauses = ["dcl.init", "over.match.ctor", "over.ics.list", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Pair { int first = 20, second = 22; };
struct Two {
  int n;
  constexpr Two(int a, int b) : n(a + b) {}
};
struct Default {
  int n;
  constexpr Default() : n(42) {}
};
struct Outer { Two a; int b = 1; };
constexpr int combine() {
  Pair from_list({19, 23});
  Pair defaults({});
  if (from_list.first != 19 || from_list.second != 23 ||
      defaults.first != 20 || defaults.second != 22)
    return 1;
  Two sum({20, 22});
  if (sum.n != 42 || Default({}).n != 42)
    return 2;
  Outer fallback({20, 21});
  return fallback.a.n + fallback.b;
}
static_assert(combine() == 42);
int main() { return combine(); }
