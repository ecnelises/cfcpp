/* cf-test
purpose = "Adjust the implicit object for a conversion from a second base"
clauses = ["class.conv.fct","class.derived"]
mode = "run"
result = 42
*/
struct A {
  int pad;
};
struct B {
  int v;
  constexpr operator int() const { return v; }
};
struct C : A, B {};
constexpr C c{{1}, {42}};
static_assert(int(c) == 42);
int main() {
  C x{{1}, {42}};
  return x;
}
