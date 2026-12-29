/* cf-test
purpose = "Do not introduce a new nested member with an out-of-line definition."
clauses = ["temp.mem.func"]
mode = "diagnose"
code = "E.member.definition"
*/
namespace lib {
struct Outer {
  struct Nested {};

  struct Inner {
    int n;
  };
};
} // namespace lib
using namespace lib;

template<class T> int Outer::Inner::add(T v) const { return n + v; } // cf-fail

int main() { return 42; }
