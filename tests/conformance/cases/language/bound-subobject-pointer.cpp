/* cf-test
purpose = "Form the address of the base in a writable static object."
clauses = ["expr.const", "conv.ptr"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : B {
  int extra;
};
D d{{40}, 2};
constexpr B *p = &d;
int main() { return p->n + d.extra; }
