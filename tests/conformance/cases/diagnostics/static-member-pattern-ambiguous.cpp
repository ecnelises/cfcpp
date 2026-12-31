/* cf-test
purpose = "Reject incomparable member patterns matching the same argument list."
clauses = ["temp.spec", "temp.deduct.partial"]
mode = "diagnose"
code = "E.template.ambiguous"
*/
struct A {
  template<class, class> static constexpr int n = 0;
};
template<class T, class U> constexpr int A::n<T *, U> = 42;
template<class T, class U> constexpr int A::n<T, U *> = 41;
int main() { return A::n<int *, int *>; } // cf-fail
