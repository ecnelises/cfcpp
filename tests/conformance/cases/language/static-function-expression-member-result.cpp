/* cf-test
purpose = "Resolve the static function's placeholder return type before deducing its address."
clauses = ["dcl.spec.auto"]
mode = "run"
result = 42
*/
struct Base {};
struct A : Base {
  static auto f(int x) { return x + 1; }
};

int main() {
  auto cb = A{}.f;
  return cb(41);
}
