/* cf-test
purpose = "Omit an equivalent noexcept(false) on the definition of a pending specialization."
clauses = ["except.spec", "temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int f(T) noexcept(false);
int get() { return f(42); }
template<class U> int f(U n) { return 42; }
int main() { return get(); }
