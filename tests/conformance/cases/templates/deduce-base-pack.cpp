/* cf-test
purpose = "Deduce a type pack from the base of a different template specialization"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class...> struct B {};
template <class T, class... P> struct D : B<T, P...> {};
template <class... T> int f(const B<T...> &) { return 40 + sizeof...(T); }
int main() { return f(D<bool, int>{}); }
