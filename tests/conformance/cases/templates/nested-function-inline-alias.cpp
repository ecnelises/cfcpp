/* cf-test
purpose = "Use a type alias in an inline namespace."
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
inline namespace v1 {
using A = Outer;
}
} // namespace lib
using namespace lib;

template<class T> int A::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
