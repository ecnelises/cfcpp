/* cf-test
purpose = "Use a designated initializer list for an anonymous array member."
clauses = ["class.union.anon","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct S {
  int h;
  union {
    int a[2];
    int b;
  };
};
constexpr S x{.h = 1, .a = {40, 1}};
int main() { return x.h + x.a[0] + x.a[1]; }
