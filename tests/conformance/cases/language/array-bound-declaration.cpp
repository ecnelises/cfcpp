/* cf-test
purpose = "Count expressions when a parenthesized declaration initializes an array"
clauses = ["dcl.init", "dcl.array"]
mode = "run"
result = 42
*/
using A = int[];
int main() {
  A a(40, 2);
  static_assert(sizeof(a) == 2 * sizeof(int));
  return a[0] + a[1];
}
