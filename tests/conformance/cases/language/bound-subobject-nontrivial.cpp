/* cf-test
purpose = "Check destruction of the enclosing class before publishing a subobject address."
clauses = ["class.temporary", "dcl.constexpr"]
mode = "run"
result = 42
*/
void outside() {}
struct C {
  int n;
  constexpr ~C() {
    if (n != 42)
      outside();
  }
};
constexpr const int &v = C{42}.n;
int main() { return v; }
