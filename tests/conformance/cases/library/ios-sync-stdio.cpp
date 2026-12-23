/* cf-test
purpose = "Changing C stream synchronization reports its previous setting."
clauses = ["ios.members.static"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
int main() {
  using B = std::ios_base;
  if (!B::sync_with_stdio(false))
    return 0;
  if (B::sync_with_stdio(true))
    return 1;
  return B::sync_with_stdio() ? 42 : 2;
}
