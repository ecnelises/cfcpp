/* cf-test
purpose = "Specialize a variable in the parent of an inline namespace."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
inline namespace N {
template<class T> inline constexpr int Value = 0;
template<class T> constexpr int get() { return Value<T>; }
} // namespace N
template<class T> inline constexpr int Value<T *> = 42;
int main() { return N::get<int *>() + N::Value<int *> - 42; }
