/* cf-test
purpose = "Empty and repeated type packs form the same class specializations as ordinary template-ids."
clauses = ["temp.alias", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... Ts> struct Count { static constexpr int n = sizeof...(Ts); };
template<class T> using Nil = Count<>;
template<class T> using Twice = Count<T, T>;
template<class T> using Twice = Count<T, T>;
int main() { return 40 + Twice<int>::n + Nil<int>::n; }
