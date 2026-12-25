/* cf-test
purpose = "A conflicting explicit class argument cannot redeclare an alias using the default."
clauses = ["temp.param", "temp.arg", "temp.alias"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class A, class B = A *> struct Holder {};
template<class T> using View = Holder<T>;
template<class U> using View = Holder<U, const U *>; // cf-fail
int main() { return 42; }
