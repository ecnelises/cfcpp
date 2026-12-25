/* cf-test
purpose = "An explicit definition forces substitution of an otherwise unused body"
clauses = ["temp.explicit", "temp.inst"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> int f(T) {
  static_assert(sizeof(T) == 0); // cf-fail
  return 1;
}
template int f(int);
