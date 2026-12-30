/* cf-test
purpose = "Repeat the qualifier in a pointer-to-member declaration and expression."
clauses = ["class.qual"]
mode = "run"
result = 42
*/
struct C {
  int i = 42;
};
int main() {
  int C::C::*p = &C::C::i;
  return C{}.*p;
}
