/* cf-test
purpose = "A requires-expression can name an explicit conversion and the function is callable."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int data;
  explicit operator int() const { return data; }
};
constexpr bool test = requires(X x) { x.operator int(); };
int main() { return test ? X{42}.operator int() : 0; }
