/* cf-test
purpose = "Multiple declarations around a definition introduce one overload."
clauses = ["temp.over.link","temp.param"]
mode = "run"
result = 42
hosted = false
*/
template <class T> T id(T x);
template <typename U> U id(U);
template <class V> V id(V n) { return n; }
template <class W> W id(W);
int main() { return id(42); }
