/* cf-test
purpose = "Reject a second definition of the same specialization."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct Box {
  int operator*() const { return 1; }
};
template<> int Box<int>::operator*() const { return 42; }
template<> int Box<int>::operator*() const { return 0; } // cf-fail
int main() {
  Box<int> x;
  return *x;
}
