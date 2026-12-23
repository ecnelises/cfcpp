/* cf-test
purpose = "Never read unconstructed block storage through the end iterator."
clauses = ["basic.life","deque.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <deque>
int main() {
  std::deque<int> d{42};
  return *d.end(); // cf-fail
}
