/* cf-test
purpose = "An alias for a class template specialization can qualify an explicit specialization of a member template."
clauses = ["temp.expl.spec", "temp.deduct.decl", "dcl.typedef"]
mode = "run"
result = 42
*/
template<class T> struct S {
  template<class U> int f(U) { return 0; }
};
using A = S<int>;
template<> template<> int A::f<int>(int n) { return n; }
int main() { return A{}.f(42); }
