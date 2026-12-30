/* cf-test
purpose = "Normalize signed int and int to the same type."
clauses = ["temp.decls", "dcl.type.simple"]
mode = "run"
result = 42
*/
template<class T> extern signed int v;
template<class U> int v = 42;
int main() { return v<int>; }
