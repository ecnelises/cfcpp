/* cf-test
purpose = "Diagnose private access outside a substitution context."
clauses = ["temp.dep", "dcl.type.decltype"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> using X = decltype(T::x); // cf-fail
class A {
  int x;
};
int main() { return X<A>(42); }
