/* cf-test
purpose = "Check the number of pattern arguments in the enclosing specialization."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class X> struct A {
  template<class T, class U> static constexpr int v = 0;
};
template<class X> template<class U> constexpr int A<X>::v<U *> = 42; // cf-fail
int main() { return A<int>::v<int *, int>; }
