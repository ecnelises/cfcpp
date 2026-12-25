/* cf-test
purpose = "A call before the definition still instantiates a dependent assertion in the selected body."
clauses = ["temp.inst", "dcl.pre"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> int get(T);
int use() { return get(42); }
template<class U> int get(U) {
  static_assert(sizeof(U) == 0); // cf-fail
  return 0;
}
