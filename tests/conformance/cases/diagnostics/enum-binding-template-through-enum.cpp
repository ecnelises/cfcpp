/* cf-test
purpose = "Enforce access on the enumeration type itself."
clauses = ["class.access", "dcl.enum"]
mode = "diagnose"
code = "E.member.access"
*/
template<int K> struct A {
private:
  enum E { v = K };
};
using X = A<42>;
int main() { return X::E::v; } // cf-fail
