/* cf-test
purpose = "Combine a directive and a using-declaration for variable templates."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> inline constexpr int Value = 0;
template<class T> constexpr int get() { return Value<T>; }
} // namespace N
namespace M {
using N::Value;
}
using namespace M;
template<class T> inline constexpr int Value<T *> = 42;
int main() { return N::get<int *>() + N::Value<int *> - 42; }
