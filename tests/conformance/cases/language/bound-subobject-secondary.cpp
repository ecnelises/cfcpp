/* cf-test
purpose = "Adjust to a second base at a nonzero offset."
clauses = ["expr.const", "conv.ptr"]
mode = "run"
result = 42
*/
struct A {
  int x;
};
struct B {
  int n;
};
struct D : A, B {};
D d{{2}, {40}};
constexpr B *b = &d;
int main() { return b->n + d.x; }
