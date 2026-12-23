/* cf-test
purpose = "The noexcept operand requires its callee's exception specification."
clauses = ["temp.inst","except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> int f(T) noexcept(T::missing); // cf-fail
static_assert(noexcept(f(42)));
