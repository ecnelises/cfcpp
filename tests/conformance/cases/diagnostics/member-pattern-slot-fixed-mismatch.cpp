/* cf-test
purpose = "Distinguish a fixed declaration from a dependent definition."
clauses = ["temp.over.link"]
mode = "diagnose"
code = "E.member.definition"
*/
template<class A, class B> struct Box {
  using Ret = int;
  template<class U> Ret get(U);
};
template<class X, class Y> template<class V> X Box<X, Y>::get(V v) { return v; } // cf-fail
Box<int, int> b;
int main() { return 42; }
