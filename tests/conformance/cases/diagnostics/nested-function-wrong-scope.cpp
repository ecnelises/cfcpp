/* cf-test
purpose = "A directive cannot authorize definition in a sibling namespace."
clauses = ["namespace.udir"]
mode = "diagnose"
code = "E.template.scope"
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
namespace other {
template<class T> int Outer::Inner::add(T v) const { return n + v; } // cf-fail
} // namespace other
int main() { return lib::Outer::Inner{19}.add(23); }
