/* cf-test
purpose = "Find a nested class through a namespace using-directive."
clauses = ["basic.lookup.qual", "namespace.udir"]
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
using namespace lib;

template<class T> int Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
