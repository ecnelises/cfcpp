/* cf-test
purpose = "Default member and constructor initializers directly list-initialize enum members."
clauses = ["dcl.init.list","class.base.init"]
mode = "run"
result = 42
*/
enum class Kind { zero };
struct S {
  Kind n{40};
};
struct T {
  Kind v;
  T(int n) : v{n} {}
};
int main() {
  S a;
  T b(2);
  return int(a.n) + int(b.v);
}
