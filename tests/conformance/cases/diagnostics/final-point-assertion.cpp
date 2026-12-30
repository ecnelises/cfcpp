/* cf-test
purpose = "A static assertion cannot rely on a specialization declared later."
clauses = ["temp.inst", "expr.const"]
mode = "diagnose"
code = "E.lookup.type"
*/
struct S {};
template<class T> struct Traits;
template<class T> constexpr int f(T) { return Traits<T>::value; } // cf-fail
static_assert(f(S{}) == 42);
int get() { return f(S{}); }
template<> struct Traits<S> {
  static constexpr int value = 42;
};
int main() { return get(); }
