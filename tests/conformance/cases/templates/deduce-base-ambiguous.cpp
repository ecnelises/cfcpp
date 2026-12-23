/* cf-test
purpose = "Reject deduction from distinct unrelated base specializations"
clauses = ["temp.deduct.call","expr.prim.req"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct B {};
struct S : B<int>, B<long> {};
template <class T> int f(const B<T> &);
template <class D>
concept unique = requires(D d) { f(d); };
static_assert(!unique<S>);
int main() { return 42; }
