/* cf-test
purpose = "Reject member selection on an object of a specialization."
clauses = ["class.access", "expr.ref"]
mode = "diagnose"
code = "E.member.access"
*/
template<int K> struct A {
private:
  enum E { v = K };
};
using X = A<42>;
int main() { return X{}.v; } // cf-fail
