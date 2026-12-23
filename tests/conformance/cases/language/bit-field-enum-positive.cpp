/* cf-test
purpose = "A one-bit unscoped enum represents both zero and one."
clauses = ["class.bit","dcl.enum"]
mode = "run"
result = 42
*/
enum BOOL { FALSE, TRUE };
struct A {
  BOOL b : 1;
  unsigned n : 6;
};
int main() {
  A a{TRUE, 41};
  return a.b == TRUE ? a.n + 1 : 0;
}
