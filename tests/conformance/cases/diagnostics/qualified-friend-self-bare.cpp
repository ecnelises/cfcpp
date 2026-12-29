/* cf-test
purpose = "A global qualifier suppresses the injected name in an ordinary class friend."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "diagnose"
code = "E.template.argument"
*/
template<class T> class X {
  friend class ::X; // cf-fail
};
int main() {
  X<int> x;
  return 42;
}
