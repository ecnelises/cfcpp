/* cf-test
purpose = "A friend introduced in a deeply nested definition belongs to the namespace containing the outer class."
clauses = ["class.friend", "class.nest"]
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
private:
  int v = 42;

public:
  friend struct Read;
};
namespace n {
struct Read {
  static int get(E::Outer::Key k) { return k.v; }
};
} // namespace n
int main() {
  n::E::Outer::Key k;
  return n::Read::get(k);
}
