/* cf-test
purpose = "Resolve a type alias naming the outer class."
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
using Container = lib::Outer;

template<class T> int Container::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
