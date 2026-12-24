/* cf-test
purpose = "A type splice can declare a local variable"
clauses = ["expr.reflect", "dcl.type.splice"]
mode = "run"
result = 42
years = [26]
*/
constexpr auto v = ^^int;
using X = [:v:];
int main() {
  typename[:v:] x = 42;
  return x;
}
