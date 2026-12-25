/* cf-test
purpose = "Support braced array and nested aggregate default member initializers in aggregate class templates"
clauses = ["class.mem", "temp.inst"]
mode = "run"
result = 42
*/
struct Inner {
  int x;
  int y;
};

template <int N = 5> struct Bundle {
  int base = N;
  int arr[3] = {N, this->base + 1, N + 2};
  int direct[2]{N + 3, base + 4};
  Inner nested = {N, base + 5};
  Inner nested_direct{base + 1, N + 2};
  Inner zeroed = {};
  int trailing[2] = {N, N + 1,};
};

int main() {
  Bundle<> b{};
  if (b.arr[0] != 5 || b.arr[1] != 6 || b.arr[2] != 7)
    return 1;
  if (b.direct[0] != 8 || b.direct[1] != 9)
    return 2;
  if (b.nested.x != 5 || b.nested.y != 10)
    return 3;
  if (b.nested_direct.x != 6 || b.nested_direct.y != 7)
    return 4;
  if (b.zeroed.x != 0 || b.zeroed.y != 0)
    return 5;
  if (b.trailing[0] != 5 || b.trailing[1] != 6)
    return 6;
  Bundle<10> b2{};
  if (b2.arr[0] != 10 || b2.arr[1] != 11 || b2.arr[2] != 12)
    return 7;
  return b.arr[0] + b.arr[1] + b.arr[2] + b.direct[0] + b.direct[1] + 7;
}
