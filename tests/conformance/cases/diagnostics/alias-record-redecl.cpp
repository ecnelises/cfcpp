/* cf-test
purpose = "Reject a redeclaration that exchanges two arguments of a class template."
clauses = ["temp.alias", "temp.arg.type"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T, class U> struct Box {};
template<class T, class U> using Alias = Box<T, U>;
template<class T, class U> using Alias = Box<U, T>; // cf-fail
int main() { return 42; }
