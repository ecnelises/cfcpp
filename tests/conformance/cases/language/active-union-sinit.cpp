/* cf-test
purpose = "Zero-initialization of a static union selects its first named member"
clauses = ["class.union","basic.life","basic.start.static","dcl.init"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
U u;
int main() { return u.a + 42; }
