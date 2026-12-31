/* cf-test
purpose = "Bind a friend template in the inline namespace of its granting class."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
namespace n {
inline namespace sub {
struct Key;
}
} // namespace n
struct n::sub::Key {
private:
  int v = 42;

public:
  template<class U> friend struct Read;
};
namespace n::sub {
template<class U> struct Read {
  static int get(Key k) { return k.v; }
};
} // namespace n::sub
int main() {
  n::sub::Key k;
  return n::sub::Read<int>::get(k);
}
