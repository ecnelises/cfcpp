/* cf-test
purpose = "Take the address of implicit global allocation in the importer with the size type spelled through sizeof."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_paddress.cppm"]
mode = "run"
result = 42
*/
import implicit_storage_paddress;
int main() {
  void *(*allocate)(decltype(sizeof(int))) = ::operator new;
  void *p = allocate(1);
  ::operator delete(p);
  return 42;
}
