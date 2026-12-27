/* cf-test
purpose = "Restore packed storage, capacity and unused tail bits after a conversion throws during append_range."
clauses = ["vector.bool", "vector.modifiers"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
struct Bit {
  int n;
  operator bool() const {
    if (n < 0) throw 7;
    return n != 0;
  }
};
struct Stop {
  Bit *last;
  friend bool operator==(Bit *p, Stop end) { return p == end.last; }
};
struct Bits {
  Bit *first, *last;
  Bit *begin() { return first; }
  Stop end() { return {last}; }
  unsigned reserve_hint() const { return 512; }
};
int main() {
  std::vector<bool> v;
  v.reserve(64);
  auto cap = v.capacity();
  v.resize(cap - 2, false);
  v[0] = true;
  auto first = v.begin();
  Bit values[] = {{1}, {1}, {0}, {1}, {-1}};
  try {
    v.append_range(values);
    return 1;
  } catch (int n) {
    if (n != 7 || v.capacity() != cap || v.size() != cap - 2) return 2;
  }
  if (first != v.begin() || !v[0] || v.back()) return 3;
  values[0].n = 0;
  try {
    v.append_range(Bits{values, values + 5});
    return 4;
  } catch (int n) {
    if (n != 7 || v.capacity() != cap || v.size() != cap - 2) return 5;
  }
  v.append_range(Bits{values, values + 2});
  if (v.capacity() != cap || v.begin() != first || v[cap - 2] || !v.back())
    return 6;
  v.append_range(Bits{values, values + 4});
  return v.size() == cap + 4 && v[0] && !v[cap] && v.back() ? 42 : 7;
}
