/* cf-test
purpose = "Reconstruct a type pack expansion with an added pointer layer, including the empty pack."
clauses = ["temp.variadic", "module.import", "temp.alias"]
units = ["units/semantic_expand_type.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_type;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
static_assert(same<Pointers<>, List<>> &&
              same<Pointers<int, double>, List<int *, double *>>);
static_assert(same<Single<int>, int>);
int main() { return 40 + Pointers<int, char>::size; }
