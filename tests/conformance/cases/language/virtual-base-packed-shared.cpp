/* cf-test
purpose = "Packed arms retain distinct access paths to a shared root when the next array element is unaligned."
clauses = ["class.mi", "cpp.pragma", "dcl.init"]
mode = "run"
result = 42
*/
#pragma pack(push, 1)
struct Root {
  int value;
};
struct Prefix {
  int first;
};
struct L : Prefix, virtual Root {
  char x;
};
struct R : virtual Root {
  short y;
};
struct Middle : L, R {
  char z;
};
struct D : Middle {
  D() : Root(), Middle() {}
  char last = 1;
};
#pragma pack(pop)
int main() {
  D objects[2];
  L *l = &objects[1];
  R *r = &objects[1];
  if (l->first || l->x || r->y || l->value || objects[1].z)
    return 1;
  r->value = 41;
  return objects[0].value ? 2 : l->value + objects[1].last;
}
