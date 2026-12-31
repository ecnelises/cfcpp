/* cf-test
purpose = "A namespace-qualified value followed by multiplication cannot declare its right operand."
clauses = ["temp.res", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N { struct X { static constexpr int value = 1; }; }
template<class T> void check() {
  N::X::value * missing; // cf-fail
}
int main() { return 42; }
