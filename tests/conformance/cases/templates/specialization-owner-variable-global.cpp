/* cf-test
purpose = "Preserve global qualification of a variable specialization."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> inline constexpr int Value = 0;
template<class T> constexpr int get() { return Value<T>; }
} // namespace N
template<class T> inline constexpr int ::N::Value<T *> = 42;
int main() { return N::get<int *>() + N::Value<int *> - 42; }
