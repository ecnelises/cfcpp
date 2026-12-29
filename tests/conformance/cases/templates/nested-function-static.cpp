/* cf-test
purpose = "Define a static member template in a nested class."
clauses = ["temp.mem.func"]
mode = "run"
result = 42
*/
namespace lib {
struct Outer {
  struct Inner {
    int n;
    template<class T> static int add(T v);
  };
};
} // namespace lib
using namespace lib;

template<class T> int Outer::Inner::add(T v) { return v + 19; }

int main() { return lib::Outer::Inner{19}.add(23); }
