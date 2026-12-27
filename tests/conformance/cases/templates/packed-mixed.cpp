/* cf-test
purpose = "A class template remembers the packing of each declarator in a member list."
clauses = ["temp.inst", "cpp.pragma", "class.mem"]
mode = "run"
result = 42
*/
#include <cstddef>
template<class T> struct Pair {
  char tag;
#pragma pack(push, 1)
  T a,
#pragma pack(pop)
    b;
};
static_assert(offsetof(Pair<int>, a) == 1);
static_assert(offsetof(Pair<int>, b) == 8);
int main() {
  Pair<int> p{3, 12, 27};
  return p.tag + p.a + p.b;
}
