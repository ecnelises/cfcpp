/* cf-test
purpose = "Distinguish a global class from a class with the same name made visible through a directive."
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
using namespace lib;
struct Outer {
  struct Inner {};
};

template<class T> int Outer::Inner::add(T v) const { return n + v; } // cf-fail

int main() { return lib::Outer::Inner{19}.add(23); }
