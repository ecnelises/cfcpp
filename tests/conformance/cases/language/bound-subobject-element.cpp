/* cf-test
purpose = "Adjust a pointer to the base within the second array element."
clauses = ["expr.const", "conv.ptr"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : B {
  int a;
};
D a[2] = {{{41}, 0}, {{42}, 0}};
constexpr const B *p = &a[1];
int main() { return p->n; }
