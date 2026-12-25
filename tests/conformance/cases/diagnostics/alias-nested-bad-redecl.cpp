/* cf-test
purpose = "Compare the position of const in a redeclared nested pointer alias."
clauses = ["temp.alias", "dcl.ptr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> using Pointer = T *;
template<class T> using Const = const Pointer<T>;
template<class T> using Const = const T *; // cf-fail
int main() { return 42; }
