/* cf-test
purpose = "Resolve qualified global array allocation and deallocation without importing the provider's private overloads."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_pdelete.cppm"]
mode = "run"
result = 42
*/
import implicit_storage_pdelete;
int main() {
  void *p = ::operator new[](4);
  ::operator delete[](p);
  return 42;
}
