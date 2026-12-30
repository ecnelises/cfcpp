/* cf-test
purpose = "Accept a unique shared virtual subobject for pointer conversion."
clauses = ["over.best.ics", "class.mi"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct L : virtual B {};
struct R : virtual B {};
struct D : L, R {};
int pick(B *) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(&d);
}
