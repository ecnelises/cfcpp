/* cf-test
purpose = "Match the exception specification of the selected specialization"
clauses = ["temp.expl.spec", "except.spec"]
mode = "diagnose"
code = "E.except.spec"
*/
template<class T> int f(T) noexcept;
template<> int f<int>(int) { return 0; } // cf-fail
