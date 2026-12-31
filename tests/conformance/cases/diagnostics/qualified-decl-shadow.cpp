/* cf-test
purpose = "A template parameter hides the outer class even when the outer class has a nested type."
clauses = ["temp.res", "temp.dep.type"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct X { using value = int; };
template<class X> void check() {
  X::value * missing; // cf-fail
}
int main() { return 42; }
