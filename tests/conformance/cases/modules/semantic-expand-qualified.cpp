/* cf-test
purpose = "Apply const to the substituted pack elements, including pointers and references."
clauses = ["temp.variadic", "module.import", "temp.alias"]
units = ["units/semantic_expand_qualified.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_qualified;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<ConstList<int, short>, List<const int, const short>>);
static_assert(same<ConstList<int *, short &>, List<int *const, short &>>);
int main() { return 42; }
