/* cf-test
purpose = "Prefer a direct comparison over a rewritten candidate on a tie."
clauses = ["over.match.oper", "over.match.best"]
mode = "run"
result = 42
hosted = true
*/
#include <compare>
struct T {
  int n;
};
bool operator==(T, int) { return true; }
bool operator==(int, T) { return false; }
bool operator<(T, int) { return true; }
std::strong_ordering operator<=>(T a, int b) { return a.n <=> b; }
int main() {
  T t{7};
  return t == 2 && !(2 == t) && t < 1 ? 42 : 1;
}
