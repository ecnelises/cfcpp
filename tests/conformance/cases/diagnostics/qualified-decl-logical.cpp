/* cf-test
purpose = "A non-type reached through a class alias cannot introduce an rvalue reference declarator."
clauses = ["temp.res", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct X { static constexpr int value = 1; };
using Model = X;
template<class T> void check() {
  Model::value && missing; // cf-fail
}
int main() { return 42; }
