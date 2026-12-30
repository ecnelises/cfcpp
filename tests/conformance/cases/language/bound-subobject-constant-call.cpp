/* cf-test
purpose = "Export a reference to a member of a constexpr function result."
clauses = ["class.temporary", "expr.const"]
mode = "run"
result = 42
*/
struct A {
  int i;
};
constexpr A make() { return {42}; }
constexpr const int &v = make().i;
int main() { return v; }
