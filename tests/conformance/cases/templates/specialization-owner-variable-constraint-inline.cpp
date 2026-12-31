/* cf-test
purpose = "Order a variable specialization from an inline namespace."
clauses = ["temp.spec", "temp.constr.order"]
mode = "run"
result = 42
*/
int answer() { return 11; }
inline namespace N {
int answer() { return 42; }
template<class T> inline constexpr int P = 0;
} // namespace N
template<class T>
  requires(sizeof(T) == 4)
inline constexpr int P<T> = 42;
int main() { return N::P<int> + N::P<char>; }
