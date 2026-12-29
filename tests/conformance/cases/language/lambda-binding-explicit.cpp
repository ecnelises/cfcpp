/* cf-test
purpose = "Preserve an explicit capture in the presence of a qualified type."
clauses = ["expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
namespace fs {
struct path {
  int x;
  int f(const path &b) const { return x + b.x; }
  path g(const path &b) const { return {x + b.x}; }
};
} // namespace fs
struct C {
  int run() const {
    int path = 40;
    auto l = [path](const fs::path &dir) { return path + dir.x; };
    return l(fs::path{2});
  }
};
int main() { return C{}.run(); }
