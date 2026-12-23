/* cf-test
purpose = "Instantiate a private copy constructor for every element in a friend class."
clauses = ["class.friend","class.copy.ctor"]
mode = "run"
result = 42
*/
struct F;
struct M {
  int n = 20;
  M() = default;

private:
  friend struct F;
  M(const M &t) : n(t.n + 1) {}
};
struct F {
  M data[2];
};
int main() {
  F a;
  F b = a;
  return b.data[0].n + b.data[1].n;
}
