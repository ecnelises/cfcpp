/* cf-test
purpose = "Reject competing outer classes found through different directives."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace lib {
struct Outer {
  struct Inner {
    int n;

    template<class T> int add(T v) const;
  };
};
} // namespace lib
namespace misc {
struct Outer {
  struct Inner {};
};
} // namespace misc
using namespace lib;
using namespace misc;

template<class T> int Outer::Inner::add(T v) const { return n + v; } // cf-fail

int main() { return lib::Outer::Inner{19}.add(23); }
