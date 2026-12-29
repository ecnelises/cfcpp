/* cf-test
purpose = "The inner class name alone does not denote a namespace member."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace lib {
struct Outer {
  struct Inner {
    int n;

    template<class T> int add(T v) const;
  };
};
} // namespace lib

template<class T> int Inner::add(T v) const { return n + v; } // cf-fail

int main() { return lib::Outer::Inner{19}.add(23); }
