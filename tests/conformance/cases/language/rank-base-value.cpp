/* cf-test
purpose = "Initialize a base parameter from a uniquely shared virtual subobject."
clauses = ["over.best.ics", "class.mi"]
mode = "run"
result = 42
*/
struct B {
  int n;
  int f() { return 42; }
};
struct D : virtual B {};
int pick(B) { return 42; }
int pick(...) { return 2; }
int main() {
  D d{};
  return pick(d);
}
