/* cf-test
purpose = "A fixed argument in an alias target cannot be replaced by a positional parameter."
clauses = ["temp.alias", "temp.arg.type"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct Box {};
template<class T> using Alias = Box<int>;
template<class T> using Alias = Box<T>; // cf-fail
int main() { return 42; }
