/* cf-test
purpose = "Allow more or fewer explicit arguments than the number of parameters in an imported variadic template-id."
clauses = ["temp.variadic", "module.import", "temp.alias"]
units = ["units/semantic_expand_fixed.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_fixed;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<Fixed<long>, List<long, long *, int>>);
static_assert(same<Empty<int>, List<>>);
int main() { return 42; }
