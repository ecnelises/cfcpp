/* cf-test
purpose = "Small signed and unsigned fields share an allocation unit in constant evaluation."
clauses = ["class.bit","expr.const"]
mode = "run"
result = 42
*/
struct X {
  signed char a : 3;
  unsigned char b : 5;
};
constexpr int f() {
  X x{-2, 17};
  return x.a + 2 * x.b + 10;
}
static_assert(f() == 42);
int main() { return f(); }
