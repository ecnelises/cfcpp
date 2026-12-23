/* cf-test
purpose = "Trap through a pointer to the removed element even within a live block."
clauses = ["basic.life","deque.modifiers"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
#include <deque>
int main() {
  std::deque<int> d{4, 2};
  int *p = &d.back();
  d.pop_back();
  return *p; // cf-fail
}
