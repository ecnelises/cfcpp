/* cf-test
purpose = "Rename the function pointer parameter within a parenthesized declarator."
clauses = ["temp.over.link"]
mode = "run"
result = 42
hosted = false
*/
template <class T> int f(T (*)(int));
template <class U> int f(U (*fn)(int)) { return fn(42); }
int id(int x) { return x; }
int main() { return f(&id); }
