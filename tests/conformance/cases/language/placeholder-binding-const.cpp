/* cf-test
purpose = "Discard multiple elements in a constexpr binding."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int a, b, c;
};
int main() {
  constexpr auto [_, _, answer] = X{1, 2, 42};
  static_assert(answer == 42);
  return answer;
}
