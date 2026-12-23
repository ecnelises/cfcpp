/* cf-test
purpose = "Select a matching intermediate class before its own base"
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct B {};
template <class T> struct B<T> : B<> {};
struct D : B<int> {};
template <class... T> int f(const B<T...> &) { return sizeof...(T) + 41; }
int main() { return f(D{}); }
