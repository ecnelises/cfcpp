/* cf-test
purpose = "A forward use of a specialized class keeps pack elements when the provider renames its pack."
clauses = ["temp.inst", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... T> struct Count;
using Empty = Count<>;
using Both = Count<int, long>;
template<class... U> struct Count { static constexpr int size = sizeof...(U); };
int main() { return 40 + Both::size + Empty::size; }
