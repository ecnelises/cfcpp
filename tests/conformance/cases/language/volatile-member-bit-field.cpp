/* cf-test
purpose = "Preserve volatile on a subobject of bit-field type"
clauses = ["class.mfct","dcl.type.cv","class.bit"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 6;
  unsigned get() volatile { return x; }
  void put(unsigned v) volatile { x = v; }
};
int main() {
  volatile S a{1};
  a.put(42);
  return a.get();
}
