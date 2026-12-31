/* cf-test
purpose = "A nested out-of-line definition befriends a template in its enclosing namespace."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
namespace n {
struct Outer {
  struct Key;
};
} // namespace n
struct n::Outer::Key {
private:
  int v = 42;

public:
  template<class U> friend struct Read;
};
namespace n {
template<class U> struct Read {
  static int get(Outer::Key k) { return k.v; }
};
} // namespace n
int main() {
  n::Outer::Key k;
  return n::Read<int>::get(k);
}
