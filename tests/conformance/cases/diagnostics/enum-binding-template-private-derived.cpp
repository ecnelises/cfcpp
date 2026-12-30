/* cf-test
purpose = "Reject an unqualified private enumerator in a derived class."
clauses = ["class.access", "class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
template<int K> struct A {
private:
  enum E { v = K };
};
using X = A<42>;
struct B : X {
  static int f() { return v; } // cf-fail
};
int main() { return B::f(); }
