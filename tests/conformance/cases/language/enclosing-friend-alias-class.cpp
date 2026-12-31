/* cf-test
purpose = "Use the actual namespace of a class defined through a namespace alias for its friend."
clauses = ["class.friend"]
mode = "run"
result = 42
*/
namespace n {
struct Key;
}
namespace space = n;
struct space::Key {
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
