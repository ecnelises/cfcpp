/* cf-test
purpose = "Select the declared non-pointer overload for an out-of-line definition."
clauses = ["temp.mem.func"]
mode = "run"
result = 42
*/
namespace lib {
struct Outer {
  struct Inner {
    int n;
    template<class T> int add(T *v) const { return *v; }
    template<class T> int add(T v) const;
  };
};
} // namespace lib
using namespace lib;

template<class T> int Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
