/* cf-test
purpose = "Instantiate a function whose definition follows its first call."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T> T id(T x);
int main() { return id(42); }
template <class U> U id(U y) { return y; }
