/* cf-test
purpose = "An object of the requested type must be aligned."
clauses = ["ptr.launder", "basic.align"]
mode = "vm-ub"
code = "E.vm.ub.alignment"
*/
#include <new>
int main() {
  alignas(int) unsigned char bytes[sizeof(int) + 1]{};
  (void)std::launder(reinterpret_cast<int*>(bytes + 1)); // cf-fail
}
