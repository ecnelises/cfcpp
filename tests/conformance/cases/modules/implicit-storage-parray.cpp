/* cf-test
purpose = "Use implicit array allocation and deallocation when the allocation header belongs to another module."
clauses = ["basic.stc.dynamic", "module.import"]
units = ["units/implicit_storage_parray.cppm"]
mode = "run"
result = 42
*/
import implicit_storage_parray;
int main() {
  int *p = new int[2]{22, 20};
  int n = p[0] + p[1];
  delete[] p;
  return n;
}
