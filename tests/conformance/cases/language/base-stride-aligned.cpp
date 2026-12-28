/* cf-test
purpose = "A base that omits complete-object alignment padding still permits one pointer increment."
clauses = ["expr.add", "dcl.align", "expr.const"]
mode = "run"
result = 42
*/
struct alignas(32) Aligned {
  int value = 39;
};
struct Derived : Aligned {
  int other = 3;
};
constexpr int test() {
  Derived d{};
  Aligned *p = &d;
  auto end = p + 1;
  if (end - p != 1 || --end != p)
    return 1;
  return (*end).value + d.other;
}
static_assert(test() == 42);
int main() { return test(); }
