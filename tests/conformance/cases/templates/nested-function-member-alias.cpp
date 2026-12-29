/* cf-test
purpose = "Define through a member alias of the nested class."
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
  using I = Inner;
};
} // namespace lib
using namespace lib;

template<class T> int Outer::I::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
