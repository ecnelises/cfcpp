/* cf-test
purpose = "A later template parameter list can add a default template argument."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f();
template <class U = int> int f() { return sizeof(U) + 38; }
int main() { return f(); }
