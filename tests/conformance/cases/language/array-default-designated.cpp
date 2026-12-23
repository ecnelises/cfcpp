/* cf-test
purpose = "Fill an omitted array between two designated members using its copy-list-initializer."
clauses = ["dcl.init.aggr","class.mem"]
mode = "run"
result = 42
*/
struct A {
  int prefix = 0;
  int a[2] = {40, 2};
  int b = 0;
};
constexpr A x{.prefix = 17, .b = 8};
static_assert(x.a[1] == 2);
int main() {
  A y{.b = 2};
  return y.a[0] + y.b;
}
