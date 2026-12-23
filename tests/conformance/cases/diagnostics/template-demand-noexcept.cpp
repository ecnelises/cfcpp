/* cf-test
purpose = "The potentially invoked destructor in noexcept requires class instantiation."
clauses = ["temp.inst","expr.unary.noexcept"]
mode = "diagnose"
code = "E.static_assert"
*/
template <class T> struct X {
  static_assert(sizeof(T) > 8); // cf-fail
};
X<int> g();
bool x = noexcept(g());
