/* cf-test
purpose = "Expand C++26 template for over self-referential aggregate defaults and temporary ranges."
clauses = ["stmt.expand"]
years = [26]
mode = "run"
result = 42
*/
struct Self {
  int a = 10;
  int b = a + 22;
};

struct TempRange {
  int vals[2];
  constexpr const int *begin() const { return vals; }
  constexpr const int *end() const { return vals + 2; }
};

constexpr int sum_self() {
  int total = 0;
  template for (auto x : Self{}) {
    total += x;
  }
  return total;
}

int main() {
  int total = sum_self();
  if (total != 42)
    return 1;
  int rtotal = 0;
  template for (auto x : TempRange{{19, 23}}) {
    rtotal += x;
  }
  return rtotal;
}
