/* cf-test
purpose = "Accept a string literal for an embedded character array."
clauses = ["over.ics.list","dcl.init.string"]
mode = "run"
result = 42
*/
struct A {
  char s[3];
};
struct B {
  int i;
};
int f(A a) { return a.s[0] - '0' + 40; }
int f(B) { return 0; }
int main() { return f({"2"}); }
