/* cf-test
purpose = "The range initializer can use an outer variable with the same spelling as the iteration variable."
clauses = ["temp.res", "basic.scope.pdecl", "stmt.ranged"]
mode = "run"
result = 42
*/
struct Data { using Item = int; };
template<class T> int fold(T x) {
  int n[2] = {x, 2};
  int result = 0;
  for (const Data::Item &n : n) result += n;
  return result;
}
int main() { return fold(40); }
