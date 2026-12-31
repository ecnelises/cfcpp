/* cf-test
purpose = "Reject an explicit member specialization missing its enclosing head."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  template<class U> static constexpr int n = 0;
};
template<> constexpr int A<char>::n<int> = 42; // cf-fail
int main() { return A<char>::n<int>; }
