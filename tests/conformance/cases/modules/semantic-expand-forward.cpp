/* cf-test
purpose = "Forward a parameter pack through a second alias with fixed arguments at both ends."
clauses = ["temp.variadic", "module.import", "temp.alias"]
units = ["units/semantic_expand_forward.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_forward;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<Forward<char>, List<short *, char *, long *>>);
int main() { return 40 + Forward<>::size; }
