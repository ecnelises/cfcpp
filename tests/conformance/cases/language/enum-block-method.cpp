/* cf-test
purpose = "Accept an unnamed enum in a member function."
clauses = ["stmt.label", "dcl.enum"]
mode = "run"
result = 42
*/
struct A {
  int f() {
    enum : unsigned { code = 42 };
    return code;
  }
};
int main() { return A{}.f(); }
