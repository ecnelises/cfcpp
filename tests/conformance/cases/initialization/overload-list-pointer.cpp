/* cf-test
purpose = "Rank base-class distance and qualification conversions after selecting the worst list element."
clauses = ["over.ics.list", "over.ics.rank", "conv.qual"]
mode = "run"
result = 42
*/
#include <initializer_list>

struct Base {};
struct Middle : Base {};
struct Leaf : Middle {};
int pick(std::initializer_list<Base *>) { return 0; }
int pick(std::initializer_list<Middle *>) { return 21; }
int qual(std::initializer_list<const volatile int *>) { return 0; }
int qual(std::initializer_list<const int *>) { return 21; }

int main() {
  Leaf leaf;
  int n = 2;
  return pick({&leaf, &leaf}) + qual({&n});
}
