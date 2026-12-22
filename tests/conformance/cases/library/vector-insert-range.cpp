/* cf-test
purpose = "Range and fill insertion handle both empty and non-empty destinations in constant evaluation."
clauses = ["vector.modifiers","vector.cons"]
mode = "constexpr"
*/
#include <vector>
constexpr int check() {
  int a[]={2,6};
  std::vector<int> v;
  auto x=v.insert(v.begin(),a,a+2);
  if (*x!=2) return 1;
  v.insert(v.begin()+1,2,17);
  return v[0]+v[1]+v[2]+v[3];
}
static_assert(check()==42);
