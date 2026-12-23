/* cf-test
purpose = "Equivalent templates require compatible exception specifications."
clauses = ["temp.over.link","except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
template <class T> int f(T) noexcept;
template <class U> int f(U y) { return y; } // cf-fail
