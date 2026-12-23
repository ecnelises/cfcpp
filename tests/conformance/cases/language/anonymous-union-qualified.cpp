/* cf-test
purpose = "Find an injected name through its enclosing namespace."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
namespace named {
static union {
  int a;
  int b;
};
} // namespace named
int main() {
  named::a = 42;
  return named::a;
}
