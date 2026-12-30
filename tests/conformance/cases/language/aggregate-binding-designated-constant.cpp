/* cf-test
purpose = "Initialize a constexpr aggregate with a reference designator."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct A {
  int value;
  const int &ref;
};
constexpr A a{.value = 40, .ref = 2};
static_assert(a.ref == 2);
int main() { return a.value + a.ref; }
