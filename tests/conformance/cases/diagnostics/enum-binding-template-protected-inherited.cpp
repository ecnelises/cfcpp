/* cf-test
purpose = "Check inherited protected access after instantiation."
clauses = ["class.access", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
template<int K> struct A {
protected:
  enum E { v = K };
};
using X = A<42>;
struct B : X {};
int main() { return B::v; } // cf-fail
