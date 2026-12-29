/* cf-test
purpose = "Accept a fully spelled namespace and member chain."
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

template<class T> int lib::Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
