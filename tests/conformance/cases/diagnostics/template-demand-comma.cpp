/* cf-test
purpose = "A discarded class operand of comma needs a definition even in decltype."
clauses = ["temp.inst","dcl.type.decltype"]
mode = "diagnose"
code = "E.static_assert"
*/
template <class T> struct X {
  static_assert(sizeof(T) > 8); // cf-fail
};
X<int> f();
using Y = decltype((f(), 2));
