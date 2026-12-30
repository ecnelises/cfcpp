/* cf-test
purpose = "Reject a missing specialization head for the member template."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct Box {
  template<class U> int operator()(U) const { return 0; }
};
template<> int Box<float>::operator()<int>(int v) const { return 38 + v; } // cf-fail
int main() {
  Box<float> x;
  return x(4);
}
