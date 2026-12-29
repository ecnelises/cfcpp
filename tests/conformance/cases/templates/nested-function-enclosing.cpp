/* cf-test
purpose = "Define in an enclosing namespace using an imported class qualifier."
clauses = ["namespace.udir"]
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
using namespace lib::deep;
namespace lib {
template<class T> int Outer::Inner::add(T v) const { return n + v; }
} // namespace lib
int main() { return lib::deep::Outer::Inner{19}.add(23); }
