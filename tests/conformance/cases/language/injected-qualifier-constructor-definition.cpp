/* cf-test
purpose = "Keep a qualified constructor definition valid."
clauses = ["class.qual", "class.ctor"]
mode = "run"
result = 42
*/
struct C {
  int i;
  C();
};
C::C() : i(42) {}
int main() { return C{}.i; }
