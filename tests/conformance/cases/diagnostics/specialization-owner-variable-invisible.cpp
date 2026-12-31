/* cf-test
purpose = "Reject a variable primary outside unqualified lookup."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
namespace N {
template<class T> inline constexpr int Value = 0;
template<class T> constexpr int get() { return Value<T>; }
} // namespace N
template<class T> inline constexpr int Value<T *> = 42; // cf-fail
int main() { return N::get<int *>() + N::Value<int *> - 42; }
