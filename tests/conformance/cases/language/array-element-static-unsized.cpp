/* cf-test
purpose = "Declare an unknown-bound static array of a forward-declared class."
clauses = ["dcl.array", "class.static.data"]
mode = "run"
result = 42
*/
struct S;
struct C {
  static S a[];
};
int main() { return 42; }
