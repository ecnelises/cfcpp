/* cf-test
purpose = "Diagnose reuse of a closed directory handle in the guest."
clauses = ["fs.class.directory.iterator"]
mode = "vm-ub"
code = "E.vm.ub.directory"
*/
extern "C" void *opendir(const char *);
extern "C" int closedir(void *);
int main() {
  auto dir = opendir(".");
  closedir(dir);
  return closedir(dir); // cf-fail
}
