/* cf-test
purpose = "Preserve a null method and the following fields in a multiple-inheritance template parameter object."
clauses = ["temp.arg.nontype", "temp.param", "conv.mem"]
mode = "run"
result = 42
*/
struct Left {
  int x;
};
struct Right {
  int y;
};
struct Pair : Left, Right {
  int z;
  int add(int n) const { return z + n; }
};
using Fn = int (Pair::*)(int) const;
struct Slot {
  Fn fn;
  int Pair::*data;
  int bias;
};
template<Slot S> const Slot *address() { return &S; }
int main() {
  auto *a = address<Slot{nullptr, nullptr, 42}>();
  auto *b = address<Slot{&Pair::add, nullptr, 10}>();
  if (a->fn || a->data || !b->fn || b->data || b->bias != 10)
    return 1;
  return a->bias;
}
