/* cf-test
purpose = "Pointer conversions favor the closer base and the least qualified compatible destination"
clauses = ["over.ics.rank"]
mode = "run"
result = 42
*/
struct A {};
struct B : A {};
struct C : B {};
int pick(A *) { return 1; }
int pick(B *) { return 2; }
int pick(void *) { return 3; }
int choose(void *) { return 40; }
int choose(const void *) { return 9; }
int main() {
  C c;
  int i = 0;
  return pick(&c) + choose(&i);
}
