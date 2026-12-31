/* cf-test
purpose = "A friend class introduced in an out-of-line class body can read its private field."
clauses = ["class.friend", "class.access"]
mode = "run"
result = 42
*/
namespace n {
struct Key;
}
struct n::Key {
private:
  int v = 42;

public:
  friend struct Read;
};
namespace n {
struct Read {
  static int get(Key k) { return k.v; }
};
} // namespace n
int main() {
  n::Key k;
  return n::Read::get(k);
}
