/* cf-test
purpose = "Explicit destruction calls the same subobject destructors as implicit destruction."
clauses = ["class.dtor", "class.union"]
mode = "run"
result = 42
*/
int trace;
struct Leaf {
  int id;
  ~Leaf() { trace = 10 * trace + id; }
};
struct Branch {
  Leaf first, last;
  ~Branch() {
    trace = 4;
    return;
  }
};
union Holder {
  Branch branch;
  Holder() : branch{{2}, {3}} {}
  ~Holder() {}
};
int main() {
  {
    Holder h;
    h.branch.~Branch();
    if (trace != 432)
      return 1;
  }
  return trace == 432 ? 42 : 2;
}
