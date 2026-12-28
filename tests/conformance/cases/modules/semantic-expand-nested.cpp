/* cf-test
purpose = "Use the full pack inside each element of a separately expanded outer pattern."
clauses = ["temp.variadic", "module.import", "temp.alias"]
units = ["units/semantic_expand_nested.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_nested;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(
    same<Rotate<char, int>,
         List<List<char, List<char, int>>, List<int, List<char, int>>>>);
int main() { return 42; }
