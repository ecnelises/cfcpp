/* cf-test
purpose = "Diagnose a missing second argument in the nested member pattern."
clauses = ["temp.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class X> struct A {
  struct B {
    template<class T, class U> static constexpr int v = 0;
  };
};
template<class X> template<class U> constexpr int A<X>::B::v<U *> = 42; // cf-fail
int main() { return A<int>::B::v<int *, int>; }
