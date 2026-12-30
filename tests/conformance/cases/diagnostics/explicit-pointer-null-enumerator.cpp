/* cf-test
purpose = "A zero-valued enumerator is not a null pointer constant."
clauses = ["expr.reinterpret.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
enum E { z };
int main() {
  auto a = (decltype(nullptr))z; // cf-fail
  return 42;
}
