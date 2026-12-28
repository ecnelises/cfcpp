/* cf-test
purpose = "Substitute each integer expression into a pack between two fixed values."
clauses = ["temp.variadic", "module.import", "temp.alias"]
units = ["units/semantic_expand_values.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_values;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<Shift<1, 4>, Values<7, 2, 5, 9>> &&
              same<Shift<>, Values<7, 9>>);
int main() { return 40 + Shift<>::size; }
