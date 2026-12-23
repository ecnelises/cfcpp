/* cf-test
purpose = "A declaration omitting the parameter name and a renamed definition refer to the same template."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T> T id(T);
template <class U> U id(U x) { return x; }
int main() { return id(42); }
