/* cf-test
purpose = "Reject a redeclaration that changes the level of qualification inside a class argument."
clauses = ["temp.alias", "temp.arg.type"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct Box {};
template<class T> using Ptr = T *;
template<class T> using Alias = Box<const Ptr<T>>;
template<class T> using Alias = Box<const T *>; // cf-fail
int main() { return 42; }
