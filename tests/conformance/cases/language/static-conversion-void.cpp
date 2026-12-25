/* cf-test
purpose = "An object pointer round trip through cv void preserves the selected object."
clauses = ["expr.static.cast", "conv.ptr", "conv.qual"]
mode = "run"
result = 42
*/
int main() {
  int n = 42;
  const void* p = &n;
  auto q = static_cast<const volatile int*>(p);
  return *q;
}
