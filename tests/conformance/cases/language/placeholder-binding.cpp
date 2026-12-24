/* cf-test
purpose = "Discard two elements of the same decomposition."
clauses = ["basic.scope.scope", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int a[]{1, 42, 2};
  auto [_, answer, _] = a;
  return answer;
}
