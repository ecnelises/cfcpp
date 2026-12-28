/* cf-test
purpose = "Instantiate an aggregate field with a nested variadic class type after importing its definition."
clauses = ["temp.variadic", "module.import", "temp.inst"]
units = ["units/semantic_expand_storage.cppm"]
mode = "run"
result = 42
*/
import semantic_expand_storage;
template<class A, class B> constexpr bool same = false;
template<class A> constexpr bool same<A, A> = true;
Store<int, char> s;
static_assert(same<decltype(s.values), List<int *, char *>>);
int main() { return 42; }
