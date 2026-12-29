/* cf-test
purpose = "Retain lookup in the original namespace."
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

namespace lib {
template<class T> int Outer::Inner::add(T v) const { return n + v; }
} // namespace lib
int main() { return lib::Outer::Inner{19}.add(23); }
