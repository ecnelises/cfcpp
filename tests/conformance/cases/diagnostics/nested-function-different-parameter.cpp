/* cf-test
purpose = "Reject a definition with a different parameter pattern."
clauses = ["temp.mem.func"]
mode = "diagnose"
code = "E.member.definition"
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

template<class T> int Outer::Inner::add(T *v) const { return n + *v; } // cf-fail

int main() { return lib::Outer::Inner{19}.add(23); }
