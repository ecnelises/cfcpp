/* cf-test
purpose = "See later patterns through a prior using-declaration."
clauses = ["temp.spec", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct R {
  static constexpr int v = 0;
};
} // namespace N
using N::R;
namespace N {
template<class T> struct R<T *> {
  static constexpr int v = 42;
};
} // namespace N
int main() { return R<int *>::v; }
