/* cf-test
purpose = "Keep the dependent exception specification lazy on an unselected forward candidate."
clauses = ["except.spec", "temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int f(T) noexcept(T::ok);
int f(int n) { return n; }
int g() { return f(42); }
template<class U> int f(U n) noexcept(U::ok) { return 0; }
int main() { return g(); }
