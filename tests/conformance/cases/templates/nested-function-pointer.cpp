/* cf-test
purpose = "Deduce a type from the pointer parameter of a nested member."
clauses = ["temp.mem.func"]
mode = "run"
result = 42
*/
namespace lib {
struct Outer {
  struct Inner {
    int n;
    template<class T> int add(T *v) const;
  };
};
} // namespace lib
using namespace lib;

template<class T> int Outer::Inner::add(T *v) const { return n + *v; }

int main() {
  int x = 23;
  return lib::Outer::Inner{19}.add(&x);
}
