/* cf-test
purpose = "Recognize a value-initialization through a type alias."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
using T = int;
int main() {
  int x = 42;
  return (T()) == 0 ? x : 0;
}
