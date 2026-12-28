/* cf-test
purpose = "Keep the address of a global function template specialization across its definition."
clauses = ["module.unit", "basic.link", "temp.over.link"]
units = ["units/attach_global_address.cppm"]
mode = "run"
result = 42
*/
import attach_global_address;
int (*p)(int) = &f<int>;
template<class U> int f(U x) { return x; }
int main() { return p == &f<int> ? p(42) : 0; }
