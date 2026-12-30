/* cf-test
purpose = "Preserve an actual anonymous union inside the defined class."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
using A = struct {
  union {
    int x;
    long y;
  };
};
int main() {
  A a{{42}};
  return a.x;
}
