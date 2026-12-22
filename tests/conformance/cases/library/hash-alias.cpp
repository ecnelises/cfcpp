/* cf-test
purpose = "Aliasing shared pointers use the stored pointer when hashing distinct array elements"
clauses = ["util.smartptr.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <memory>
int main() {
  auto owner = std::make_shared<int[]>(3);
  std::shared_ptr<int> alias(owner, owner.get() + 1);
  return std::hash<decltype(alias)>{}(alias) ==
                 std::hash<int *>{}(owner.get() + 1)
             ? 42
             : 0;
}
