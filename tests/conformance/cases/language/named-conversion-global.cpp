/* cf-test
purpose = "Resolve a global qualifier at the beginning of the conversion type."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
namespace n {
struct X {
  int x;
};
} // namespace n
struct T {
  operator n::X() { return n::X{42}; }
};
int main() {
  T t;
  return t.operator ::n::X().x;
}
