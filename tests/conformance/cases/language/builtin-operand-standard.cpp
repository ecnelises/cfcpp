/* cf-test
purpose = "A standard derived-to-base conversion beats a user-defined conversion."
clauses = ["over.match.oper", "over.ics.rank"]
mode = "run"
result = 42
*/
struct B {};
struct C : B {
  operator int() const { return 0; }
};
int operator-(B) { return 42; }
int main() { return -C{}; }
