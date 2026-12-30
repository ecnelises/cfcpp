/* cf-test
purpose = "Apply alignas to the class being defined."
clauses = ["dcl.typedef", "dcl.align"]
mode = "run"
result = 42
*/
using A = struct alignas(16) {
  int x;
};
int main() {
  A a{26};
  return a.x + alignof(A);
}
