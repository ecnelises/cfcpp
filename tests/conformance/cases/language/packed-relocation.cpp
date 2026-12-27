/* cf-test
purpose = "A global pointer and reference designate a packed member through static initialization."
clauses = ["basic.start.static", "dcl.init.ref", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct Record { char tag; int n; };
#pragma pack(pop)
Record object{2, 40};
int *const pointer = &object.n;
int &reference = object.n;
int main() {
  reference += object.tag;
  return *pointer;
}
