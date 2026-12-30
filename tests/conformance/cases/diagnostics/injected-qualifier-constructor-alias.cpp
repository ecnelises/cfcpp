/* cf-test
purpose = "A type alias in the qualifier does not change the constructor name."
clauses = ["class.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct B {
  int i = 42;
};
using A = B;
int main() {
  A::B b; // cf-fail
  return b.i;
}
