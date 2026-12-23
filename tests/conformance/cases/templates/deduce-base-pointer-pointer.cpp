/* cf-test
purpose = "Exclude a second level of indirection from the derived class alternative"
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct B {};
struct S : B<int> {};
template <class T> int f(B<T> **);
template <class D>
concept indirect = requires(D **v) { f(v); };
static_assert(!indirect<S>);
int main() { return 42; }
