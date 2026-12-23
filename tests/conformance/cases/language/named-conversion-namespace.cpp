/* cf-test
purpose = "A globally qualified result in the declaration matches a namespace-qualified call."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
namespace n {
struct T {
  int x;
};
} // namespace n
struct X {
  operator ::n::T() const { return {42}; }
};
int main() { return X{}.operator n::T().x; }
