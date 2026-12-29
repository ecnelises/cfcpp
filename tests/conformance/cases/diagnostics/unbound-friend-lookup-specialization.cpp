/* cf-test
purpose = "A hidden primary is not visible to ordinary lookup of a specialization in a second grant."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template"
*/
struct A {
  template<class> friend struct F;
};
struct B {
  friend struct F<int>; // cf-fail
};
int main() { return 42; }
