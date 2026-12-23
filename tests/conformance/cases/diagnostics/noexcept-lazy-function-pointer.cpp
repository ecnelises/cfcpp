/* cf-test
purpose = "A throwing function cannot initialize a pointer to a nonthrowing function."
clauses = ["temp.inst","except.spec"]
mode = "diagnose"
code = "E.type.conversion"
*/
template <class T> int f(T t) noexcept(sizeof(T) == 1) { return t; }
int (*p)(int) noexcept = &f<int>; // cf-fail
