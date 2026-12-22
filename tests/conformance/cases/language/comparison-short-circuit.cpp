/* cf-test
purpose = "After a decisive comparison no subsequent array element comparison is evaluated."
clauses = ["class.spaceship","class.eq"]
mode = "run"
result = 42
*/
#include <compare>
int count;
struct Part {
  int n;
  auto operator<=>(const Part& b) const { ++count;return n<=>b.n; }
  bool operator==(const Part& b) const { ++count;return n==b.n; }
};
struct Parts {
  Part a[3];
  auto operator<=>(const Parts&) const=default;
};
int main() {
  Parts x{{{1},{2},{3}}}, y{{{1},{3},{4}}};
  if(!(x<y) || count!=2) return 1;
  if(x==y || count!=4) return 2;
  return 42;
}
