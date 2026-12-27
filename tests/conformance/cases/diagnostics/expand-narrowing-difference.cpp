/* cf-test
purpose = "A non-representable expansion index narrows in the direct-list-initialized iterator difference."
clauses = ["stmt.expand", "dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
years = [26]
*/
struct Iter {
  int *p;
  constexpr Iter &operator++() { ++p; return *this; }
  constexpr int &operator*() const { return *p; }
};
constexpr bool operator!=(Iter a, Iter b) { return a.p != b.p; }
bool operator-(Iter, Iter);
constexpr Iter operator+(Iter it, bool off) { return {it.p + off}; }
struct Range {
  int values[3];
  constexpr Iter begin() { return {values}; }
  constexpr Iter end() { return {values + 3}; }
};
int main() {
  Range r{{10, 12, 20}};
  int sum = 0;
  template for (int x : r) { sum += x; } // cf-fail
  return sum;
}
