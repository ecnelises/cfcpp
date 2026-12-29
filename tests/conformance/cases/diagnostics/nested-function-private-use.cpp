/* cf-test
purpose = "Defining a private nested class member grants no access to an unrelated caller."
clauses = ["temp.mem.func", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
namespace lib {
class Outer {
  struct Inner {
    int n;

    template<class T> int add(T v) const;
  };
};
} // namespace lib
using namespace lib;

template<class T> int Outer::Inner::add(T v) const { return n + v; }

int main() { return lib::Outer::Inner{19}.add(23); } // cf-fail
