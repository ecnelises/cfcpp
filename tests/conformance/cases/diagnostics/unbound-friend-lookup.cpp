/* cf-test
purpose = "A friend introduction alone does not make an unqualified template-id visible."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template"
*/
struct A {
  template<class> friend struct F;
};
F<int> *x; // cf-fail
int main() { return 42; }
