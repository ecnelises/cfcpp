/* cf-test
purpose = "A scoped enum can be direct-list-initialized from a representable constant."
clauses = ["dcl.enum","dcl.init.list"]
mode = "run"
result = 42
*/
enum class E : unsigned char {};
int main() {
  constexpr E x{40};
  E y = E{2};
  return int(x) + int(y);
}
