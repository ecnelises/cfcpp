/* cf-test
purpose = "A fixed type alias is equivalent to its underlying type."
clauses = ["temp.decls", "dcl.typedef"]
mode = "run"
result = 42
*/
using L = long;
template<class T> extern L v;
template<class U> long v = 42;
int main() { return v<int>; }
