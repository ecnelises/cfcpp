/* cf-test
purpose = "Reject an alias redeclaration that refers to a different primary class template."
clauses = ["temp.alias", "temp.arg.type"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct Box {};
template<class T> struct Other {};
template<class T> using Alias = Box<T>;
template<class T> using Alias = Other<T>; // cf-fail
int main() { return 42; }
