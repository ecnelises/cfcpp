/* cf-test
purpose = "Define a private nested class member and use it from the enclosing class."
clauses = ["temp.mem.func", "class.access"]
mode = "run"
result = 42
*/
namespace lib {
class Outer {
  struct Inner {
    int n;
    template<class T> int add(T v) const;
  };

public:
  static int answer() { return Inner{19}.add(23); }
};
} // namespace lib
using namespace lib;

template<class T> int Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::answer(); }
