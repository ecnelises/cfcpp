/* cf-test
purpose = "Define a potentially throwing template with explicit noexcept(false) after a call."
clauses = ["except.spec", "temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int f(T);
int get() { return f(42); }
template<class U> int f(U n) noexcept(false) { return 42; }
int main() { return get(); }
