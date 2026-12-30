/* cf-test
purpose = "Reject an empty template argument list on a non-template member."
clauses = ["temp.expl.spec", "temp.arg.explicit"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  int operator*() { return 0; }
};
template<> int A<int>::operator* <>() { return 42; } // cf-fail
int main() { return 42; }
