/* cf-test
purpose = "Normalize the elaborated name of an enumeration result."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
enum E { a = 42 };
template<class T> enum E f(T);
template<class U> E f(U) { return a; }
int main() { return f(0); }
