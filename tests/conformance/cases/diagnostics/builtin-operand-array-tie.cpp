/* cf-test
purpose = "An array reference conversion can compete with another pointer result."
clauses = ["over.built", "conv.array"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
using A = int[2];
struct C {
  A a{};
  operator A &() { return a; }
  operator double *() { return nullptr; }
};
int main() {
  C c;
  return *c; // cf-fail
}
