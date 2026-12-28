/* cf-test
purpose = "Rank mixed base adjustments in either element order, including null pointer conversions and an omitted array element."
clauses = ["over.ics.list", "over.ics.rank", "conv.ptr"]
mode = "run"
result = 42
*/
#include <initializer_list>

struct Root {};
struct Mid : Root {};
struct Leaf : Mid {};
int pick(std::initializer_list<Root *>) { return 0; }
int pick(std::initializer_list<Mid *>) { return 7; }
int array(Root *(&&)[3]) { return 0; }
int array(Mid *(&&)[3]) { return 7; }

int main() {
  Leaf leaf;
  Mid mid;
  return pick({&mid, &leaf}) + pick({&leaf, &mid}) +
         pick({nullptr, &leaf}) + pick({&leaf, nullptr}) +
         array({&mid, &leaf}) + array({&leaf, &mid});
}
