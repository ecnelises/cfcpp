/* cf-test
purpose = "Keep a variable template alignment distinct from a function parameter list, including a same-spelled qualified operand."
clauses = ["dcl.align", "temp.inst"]
mode = "run"
result = 42
*/
namespace Size { constexpr int value = 8; }
template<class T> alignas(Size::value * sizeof(T)) inline char value = 42;
int main() {
    return reinterpret_cast<unsigned long long>(&value<short>) % 16 ? 1 : value<short>;
}
