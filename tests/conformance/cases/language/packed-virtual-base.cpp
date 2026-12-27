/* cf-test
purpose = "A packed complete object initializes its virtual base and preserves the base adjustment."
clauses = ["class.mi", "class.base.init", "cpp.pragma"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct A { int n = 40; };
struct B : virtual A { char c = 2; };
#pragma pack(pop)
int main() {
  B objects[2];
  A *a = &objects[1];
  return a->n + objects[1].c;
}
