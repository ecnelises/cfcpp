/* cf-test
purpose = "A pragma operator changes packing during expansion of an object declaration."
clauses = ["cpp.pragma.op", "cpp.rescan"]
mode = "run"
result = 42
*/
#define PACK(...) _Pragma(#__VA_ARGS__)
#define ITEM(Name) PACK(pack(push,1)) struct Name { char tag; int n; }; \
                   PACK(pack(pop))
ITEM(First)
struct Second { char tag; int n; };
static_assert(sizeof(First) == 5 && sizeof(Second) == 8);
int main() {
  First a{2, 40};
  return a.n + a.tag;
}
