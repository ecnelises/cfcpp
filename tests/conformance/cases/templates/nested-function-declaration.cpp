/* cf-test
purpose = "Bind an enclosing class introduced with using."
clauses = ["basic.lookup.qual", "namespace.udecl"]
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
using lib::Outer;

template<class T> int Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
