/* cf-test
purpose = "Define a class member using a leading global qualifier."
clauses = ["dcl.meaning", "class.mfct"]
mode = "run"
result = 42
*/
struct A {
  int f();
};
int ::A::f() { return 42; }
int main() { return A{}.f(); }
