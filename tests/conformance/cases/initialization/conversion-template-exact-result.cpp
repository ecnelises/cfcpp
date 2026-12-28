/* cf-test
purpose = "Allow array decay and dropping noexcept from ordinary and member function pointers after conversion function templates."
clauses = ["temp.deduct.conv", "over.ics.user", "over.match.conv", "conv.fctptr", "conv.array"]
mode = "run"
result = 42
*/
int read() noexcept { return 12; }
struct Item { int get() const noexcept { return 30; } };
using Func = int (*)() noexcept;
using Method = int (Item::*)() const noexcept;
struct Source {
  template<class = void> operator Func() const { return read; }
  template<class = void> operator Method() const { return &Item::get; }
};
int data[2] = {12, 30};
using Pair = int[2];
struct Array {
  template<class = void> operator Pair &() const { return data; }
};
int main() {
  int (*fn)() = Source{};
  int (Item::*method)() const = Source{};
  const int *values = Array{};
  if (values != data)
    return 1;
  Item item;
  return fn() + (item.*method)();
}
