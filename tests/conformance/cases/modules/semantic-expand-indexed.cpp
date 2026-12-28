/* cf-test
purpose = "Retain the selected boundary types on both sides of a transformed pack."
clauses = ["temp.variadic", "module.import", "temp.alias", "temp.type"]
years = [26]
units = ["units/semantic_expand_indexed.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_indexed;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<Around<int, short>, List<int, int *, short *, short>>);
int main() { return 38 + Around<int, char>::size; }
