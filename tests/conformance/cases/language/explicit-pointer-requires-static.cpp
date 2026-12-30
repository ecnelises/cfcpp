/* cf-test
purpose = "Reject static_cast in a pointer-to-integer requirement."
clauses = ["expr.type.conv", "expr.prim.req", "expr.static.cast"]
mode = "run"
result = 42
*/
using Word = unsigned long long;
template<class T>
concept C = requires(T t) { static_cast<Word>(t); };
static_assert(!C<int *>);
int main() { return 42; }
