/* cf-test
purpose = "Use a direct match before considering a base specialization"
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct B {};
template <class T> struct B<T> : B<> {};
template <class... T> int f(const B<T...> &) { return sizeof...(T) + 41; }
int main() { return f(B<int>{}); }
