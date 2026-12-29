/* cf-test
purpose = "A new class template cannot introduce a non-final parameter pack even as a friend."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.pack"
*/
struct B {
  template<class..., class> friend struct F; // cf-fail
};
struct S {
  template<class> friend struct F;
};
int main() { return 42; }
