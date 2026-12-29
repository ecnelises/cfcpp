/* cf-test
purpose = "Match the member template after renaming its parameter."
clauses = ["temp.mem.func"]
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
using namespace lib;

template<class U> int Outer::Inner::add(U v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); }
