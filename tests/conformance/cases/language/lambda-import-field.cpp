/* cf-test
purpose = "Allow a block using-declaration to hide a field of the captured object"
clauses = ["basic.lookup.unqual", "namespace.udecl", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
namespace lib {
constexpr int which(int x) { return x + 2; }
} // namespace lib
struct S {
  int which = 40;
  constexpr int run() {
    return [this] {
      using lib::which;
      return which(this->which);
    }();
  }
};
static_assert(S{}.run() == 42);
int main() { return S{}.run(); }
