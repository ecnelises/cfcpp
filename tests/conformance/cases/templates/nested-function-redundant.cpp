/* cf-test
purpose = "Two directives leading to the same class are unambiguous."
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
namespace alt {
using lib::Outer;
}
using namespace alt;
using namespace lib;

template<class T> int Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
