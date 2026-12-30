/* cf-test
purpose = "Declare a bounded static array of the current class."
clauses = ["dcl.array", "class.static.data"]
mode = "run"
result = 42
*/
struct S;
struct C {
  static C a[2];
};
int main() { return 42; }
