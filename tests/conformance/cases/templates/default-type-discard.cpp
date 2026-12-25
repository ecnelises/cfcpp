/* cf-test
purpose = "An invalid default discards a partial specialization even if the alias ignores the argument."
clauses = ["temp.param", "temp.arg", "temp.alias", "temp.deduct.type", "dcl.ref"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U &> using Discard = void;
template<class T, class = void> struct Check { static constexpr int n = 40; };
template<class T> struct Check<T, Discard<T>> { static constexpr int n = 2; };
int main() { return Check<void>::n + Check<int>::n; }
