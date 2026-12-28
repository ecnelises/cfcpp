/* cf-test
purpose = "Distinguish structural arguments naming the same method and field through repeated base subobjects."
clauses = ["temp.type", "temp.arg.nontype", "conv.mem", "expr.mptr.oper"]
mode = "run"
result = 42
*/
struct Base {
  int x;
  int get() const { return x; }
};
struct Left : Base {
  int l;
};
struct Right : Base {
  int r;
};
struct Both : Left, Right {
  int m;
};
using Fn = int (Both::*)() const;
using Data = int Both::*;
struct Slot {
  Fn f;
  Data data;
};
template<Slot S> const Slot *address() { return &S; }
int main() {
  Both x{{{20}, 1}, {{22}, 2}, 3};
  auto *l = address<Slot{
      static_cast<Fn>(static_cast<int (Left::*)() const>(&Base::get)),
      static_cast<Data>(static_cast<int Left::*>(&Base::x))}>();
  auto *r = address<Slot{
      static_cast<Fn>(static_cast<int (Right::*)() const>(&Base::get)),
      static_cast<Data>(static_cast<int Right::*>(&Base::x))}>();
  if (l == r || x.*l->data != 20 || x.*r->data != 22)
    return 1;
  return (x.*l->f)() + (x.*r->f)();
}
