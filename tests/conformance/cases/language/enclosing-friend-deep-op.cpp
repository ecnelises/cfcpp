/* cf-test
purpose = "Find a hidden binary operator in a multiply nested qualified definition."
clauses = ["basic.lookup.argdep", "class.friend"]
mode = "run"
result = 42
*/
namespace n {
struct E {
  struct Outer {
    struct Key;
  };
};
} // namespace n
struct n::E::Outer::Key {
  int v = 42;
  friend int operator+(Key a, int b) { return a.v + b; }
};
int main() {
  n::E::Outer::Key k;
  return k + 0;
}
