/* cf-test
purpose = "Qualify the variable primary with a namespace alias."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> inline constexpr int Value = 0;
template<class T> constexpr int get() { return Value<T>; }
} // namespace N
namespace Alias = N;
template<class T> inline constexpr int Alias::Value<T *> = 42;
int main() { return N::get<int *>() + N::Value<int *> - 42; }
