/* cf-test
purpose = "Diagnose a specialization after using the primary definition."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct Box {
  int operator*() const { return 1; }
};
int test() { return *Box<int>{}; }
template<> int Box<int>::operator*() const { return 42; } // cf-fail
int main() {
  Box<int> x;
  return *x;
}
