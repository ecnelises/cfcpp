/* cf-test
purpose = "Prefer the conversion with a better implicit object binding."
clauses = ["over.built", "over.ics.rank"]
mode = "run"
result = 42
*/
struct C {
  operator int() const { return 2; }
  operator int() { return 42; }
};
int main() {
  C c;
  return +c;
}
