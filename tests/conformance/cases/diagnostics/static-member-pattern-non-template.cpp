/* cf-test
purpose = "Reject specialization of an ordinary static data member."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct A {
  static constexpr int n = 0;
};
template<class T> constexpr int A::n<T *> = 42; // cf-fail
int main() { return 42; }
