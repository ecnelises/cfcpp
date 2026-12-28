/* cf-test
purpose = "Use the potentially throwing specialization before its definition and query it afterwards."
clauses = ["except.spec", "temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int f(T) noexcept(sizeof(T) == 1);
int get() { return f(42); }
template<class U> int f(U n) noexcept(sizeof(U) == 1) { return 42; }
static_assert(!noexcept(f(1)));
int main() { return get(); }
