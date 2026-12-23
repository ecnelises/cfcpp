/* cf-test
purpose = "Preserve argument order in all four range modifiers and from_range deduction."
clauses = ["deque.cons","deque.modifiers"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <deque>
int main() {
  int a[] = {20, 22};
  std::deque d(std::from_range, a);
  int b[] = {1, 2};
  d.prepend_range(b);
  d.append_range(b);
  int c[] = {3, 4};
  auto p = d.insert_range(d.cbegin() + 2, c);
  int s = d[4] + d[5];
  bool ok = *p == 3 && d[1] == 2 && d[6] == 1;
  d.assign_range(a);
  return ok && d.size() == 2 ? s : 1;
}
