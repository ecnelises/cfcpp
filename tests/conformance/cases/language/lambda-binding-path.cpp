/* cf-test
purpose = "Capture an object when the parameter has a qualified type with the same spelling."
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
    auto path = fs::path{40};
    auto l = [&](const fs::path &dir) { return path.f(dir); };
    return l(fs::path{2});
  }
};
int main() { return C{}.run(); }
