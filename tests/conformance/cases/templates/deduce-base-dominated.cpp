/* cf-test
purpose = "Exclude a less derived class even if another route reaches it directly"
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class... T> struct B {};
template <class T> struct B<T> : B<> {};
struct D : B<>, B<int> {};
template <class... T> int f(const B<T...> &) { return sizeof...(T) + 41; }
int main() { return f(D{}); }
