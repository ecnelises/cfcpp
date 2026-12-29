/* cf-test
purpose = "Ignore an object that hides a class in ordinary lookup."
clauses = ["namespace.udir", "basic.lookup.qual"]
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
namespace lib {
int Outer;
}
using namespace lib;

template<class T> int Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
