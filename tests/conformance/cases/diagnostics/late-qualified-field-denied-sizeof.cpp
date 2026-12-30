/* cf-test
purpose = "Require access for an unevaluated protected name."
clauses = ["expr.prim.id", "expr.sizeof"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> int q() { return sizeof(T::x); } // cf-fail
class A {
protected:
  int x;
};
int main() { return q<A>(); }
