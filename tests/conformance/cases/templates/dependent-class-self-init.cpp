/* cf-test
purpose = "Support earlier-field and this-dependent default member initializers in aggregate class templates"
clauses = ["class.mem", "temp.inst"]
mode = "run"
result = 42
*/
template <int N = 10> struct Pair {
  int a = N;
  int b = a + 2;
  int c = this->b * 2;
};

int main() {
  Pair<> p{};
  return p.a + p.b + p.c - 4;
}
