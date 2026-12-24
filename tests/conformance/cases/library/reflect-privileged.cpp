/* cf-test
purpose = "Use the access of the enclosing member function"
clauses = ["meta.reflection.access.context", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {
private:
  int m = 42;

public:
  static consteval auto what() {
    return nonstatic_data_members_of(^^S, access_context::current()).size();
  }
};
static_assert(S::what() == 1);
int main() { return 42; }
