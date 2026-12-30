/* cf-test
purpose = "Reject an extra explicit specialization head on an ordinary member."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct Box {
  int operator*() const { return 1; }
};
template<> template<> int Box<int>::operator*() const { return 42; } // cf-fail
int main() {
  Box<int> x;
  return *x;
}
