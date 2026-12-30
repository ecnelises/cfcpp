/* cf-test
purpose = "An unresolved function template specialization cannot initialize the integer return value."
clauses = ["dcl.ambig.res", "over.over"]
mode = "diagnose"
code = "E.type.conversion"
*/
template<class T> T f(T);
int main() { return f<int>; } // cf-fail
