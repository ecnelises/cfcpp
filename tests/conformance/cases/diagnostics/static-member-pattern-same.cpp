/* cf-test
purpose = "Reject a pattern that repeats the primary without a stronger constraint."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct A {
  template<class> static constexpr int n = 0;
};
template<class T> constexpr int A::n<T> = 42; // cf-fail
int main() { return A::n<int>; }
