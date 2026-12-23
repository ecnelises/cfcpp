/* cf-test
purpose = "A retained slot in an arena cannot be deleted twice."
clauses = ["expr.new","expr.delete"]
mode = "vm-ub"
code = "E.vm.ub.deallocation"
*/
#include <new>
#include <cstdlib>
alignas(int) unsigned char data[8];
struct S {
  int v;
  void *operator new(std::size_t) { return data; }
  void operator delete(void *) {}
};
int main() {
  auto p = new S{1};
  delete p;
  delete p; // cf-fail
}
