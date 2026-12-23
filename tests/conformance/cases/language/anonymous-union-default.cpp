/* cf-test
purpose = "Use exactly one variant initializer during default initialization."
clauses = ["class.union.anon","dcl.init"]
mode = "run"
result = 42
*/
struct S {
  union {
    long a;
    int b = 42;
  };
};
constexpr S s;
static_assert(s.b == 42);
int main() {
  S x;
  return x.b;
}
