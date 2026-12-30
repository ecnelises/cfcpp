/* cf-test
purpose = "Use the current class as the element of an array alias."
clauses = ["dcl.array", "class.mem"]
mode = "run"
result = 42
*/
struct S;
struct C {
  using A = C[2];
};
int main() { return 42; }
