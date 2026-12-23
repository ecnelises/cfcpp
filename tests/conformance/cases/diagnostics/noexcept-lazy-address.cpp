/* cf-test
purpose = "Taking the address of a function specialization requires its exception condition."
clauses = ["temp.inst","except.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> int f(T) noexcept(T::missing); // cf-fail
auto p = &f<int>;
