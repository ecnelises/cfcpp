/* cf-test
purpose = "Override the anonymous default variant with a designator."
clauses = ["class.union.anon","dcl.init.aggr"]
mode = "run"
result = 42
*/
struct S {
  union {
    long a;
    int b = 42;
  };
};
int main() {
  S x{};
  S y{.a = 40};
  return x.b == 42 && y.a == 40 ? 42 : 1;
}
