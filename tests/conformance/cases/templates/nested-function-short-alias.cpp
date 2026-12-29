/* cf-test
purpose = "A direct alias to the inner class does not require the outer prefix."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace lib {
struct Outer {
  struct Inner {
    int n;
    template<class T> int add(T v) const;
  };
};
} // namespace lib
using I = lib::Outer::Inner;

template<class T> int I::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
