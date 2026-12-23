/* cf-test
purpose = "Name a nonvirtual base subobject of an unspecified object."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct B {
  constexpr int f() { return 42; }
  int i;
};
struct D : B {};
void g(D &x) { static_assert(static_cast<B &>(x).f() == 42); }
int main() { return 42; }
