/* cf-test
purpose = "Reject a discarded call with too few arguments."
clauses = ["basic.def.odr", "over.match"]
mode = "diagnose"
code = "E.overload.none"
*/
void f(int);
int main() {
  if constexpr (false)
    f(); // cf-fail
  return 42;
}
