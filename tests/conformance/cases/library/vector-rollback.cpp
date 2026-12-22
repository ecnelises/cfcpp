/* cf-test
purpose = "If a copy during reserve throws then the allocation, size and existing elements are unchanged."
clauses = ["vector.capacity"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
int live;
struct Entry {
  int n;
  Entry(int v):n(v) { ++live; }
  Entry(const Entry& a):n(a.n) {
    if(n==2) throw 12;
    ++live;
  }
  ~Entry() { --live; }
};
int main() {
  std::vector<Entry> v;
  v.reserve(3);
  v.emplace_back(1);
  v.emplace_back(2);
  v.emplace_back(3);
  auto p=v.data();
  auto cap=v.capacity();
  try { v.reserve(cap+1); return 1; }
  catch (int n) {
    if(n!=12 || live!=3 || v.size()!=3 || p!=v.data() || cap!=v.capacity()) return 2;
    return v[0].n==1 && v[1].n==2 && v[2].n==3 ? 42 : 3;
  }
}
