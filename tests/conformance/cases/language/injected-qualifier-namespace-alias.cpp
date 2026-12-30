/* cf-test
purpose = "Resolve an injected class name through a namespace alias."
clauses = ["class.qual"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  static constexpr int k = 42;
};
} // namespace N
namespace M = N;
int main() { return M::X::X::k; }
