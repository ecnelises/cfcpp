/* cf-test
purpose = "Locate the friend class template of a child namespace class defined from its parent."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
namespace n {
namespace sub {
struct Key;
}
} // namespace n
namespace n {
struct sub::Key {
private:
  int v = 42;

public:
  template<class U> friend struct Read;
};
} // namespace n
namespace n::sub {
template<class U> struct Read {
  static int get(Key k) { return k.v; }
};
} // namespace n::sub
int main() {
  n::sub::Key k;
  return n::sub::Read<int>::get(k);
}
