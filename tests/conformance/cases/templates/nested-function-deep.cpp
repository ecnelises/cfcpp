/* cf-test
purpose = "Resolve two nested classes after an imported name."
clauses = ["basic.lookup.qual", "class.nest"]
mode = "run"
result = 42
*/
namespace lib {
struct Outer {
  struct More {
    struct Inner {
      int n;
      template<class T> int add(T v) const;
    };
  };
};
} // namespace lib
using namespace lib;

template<class T> int Outer::More::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::More::Inner{19}.add(23); }
