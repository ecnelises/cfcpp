/* cf-test
purpose = "Find a function imported inside a lambda before members of the captured object"
clauses = ["basic.lookup.unqual", "namespace.udecl", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
namespace lib {
constexpr int pick(int) { return 42; }
} // namespace lib
struct X {
  int n = 1;
  constexpr int pick() { return 5; }
  constexpr int run() {
    return [&] {
      using lib::pick;
      return pick(n);
    }();
  }
};
int main() { return X{}.run(); }
