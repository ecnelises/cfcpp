/* cf-test
purpose = "Assign a member after a jump across a trivial class declaration."
clauses = ["stmt.dcl", "class.ctor"]
mode = "run"
result = 42
*/
struct S {
  int x;
};
void set(int &v) { v = 42; }
int test(int n) {
  if (n)
    goto target;
  S a;
  return 3;
target: {
  set(a.x);
  return a.x;
}
}
int main() { return test(1); }
