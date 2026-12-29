/* cf-test
purpose = "Normalize a trailing return alias against a leading return type."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> using R = T;
template<class T> auto f(T) -> R<T>;
template<class U> U f(U x) { return x; }
int main() { return f(42); }
