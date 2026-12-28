/* cf-test
purpose = "Bind the arguments of a qualified variable specialization in their written scope."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
namespace lib {
template<class T, auto V> constexpr int value = 2;
using Item = double;
} // namespace lib
using Item = int;
template<> constexpr int lib::value<Item, 42> = 40;
int main() { return lib::value<int, 42> + lib::value<int, 42u>; }
