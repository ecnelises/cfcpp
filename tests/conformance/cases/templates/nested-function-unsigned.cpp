/* cf-test
purpose = "Preserve the declared result type of the member."
clauses = ["temp.mem.func"]
mode = "run"
result = 42
*/
namespace lib {
struct Outer {
  struct Inner {
    int n;
    template<class T> unsigned add(T v) const;
  };
};
} // namespace lib
using namespace lib;

template<class T> unsigned Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
