/* cf-test
purpose = "Follow a directive naming a namespace alias."
clauses = ["namespace.udir"]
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
namespace shortname = lib;
using namespace shortname;

template<class T> int Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
