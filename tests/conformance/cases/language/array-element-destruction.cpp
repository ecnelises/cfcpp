/* cf-test
purpose = "Destroy every element of an earlier array alias."
clauses = ["basic.types", "class.dtor"]
mode = "run"
result = 42
*/
struct S;
using A = S[2];
int n = 0;
struct S {
  ~S() { n += 21; }
};
int main() {
  {
    A a;
  }
  return n;
}
