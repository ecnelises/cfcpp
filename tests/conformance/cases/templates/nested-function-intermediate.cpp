/* cf-test
purpose = "A namespace found through a directive can supply the next component."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace lib::deep {
struct Outer {
  struct Inner {
    int n;
    template<class T> int add(T v) const;
  };
};
} // namespace lib::deep
using namespace lib;

template<class T> int deep::Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::deep::Outer::Inner{19}.add(23); }
