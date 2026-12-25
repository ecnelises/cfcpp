/* cf-test
purpose = "Provide the destructor explicitly for a union with a user-provided default constructor."
clauses = ["class.dtor", "class.default.ctor"]
mode = "run"
result = 42
*/
union Ref {
  Ref(int n = 42) : value(n) {}
  ~Ref() {}
  int value;
};
int main() {
  Ref r;
  return r.value;
}
