/* cf-test
purpose = "Diagnose full specialization after instantiation."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct A {
  template<class> static constexpr int n = 0;
};
static_assert(A::n<int> == 0);
template<> constexpr int A::n<int> = 42; // cf-fail
int main() { return 42; }
