/* cf-test
purpose = "Expand object pointers and their matching destructor types in lockstep."
clauses = ["module.reach", "temp.dep", "expr.prim.id.dtor"]
units = ["units/semantic_dtor_pack.cppm"]
mode = "run"
result = 42
*/
import semantic_dtor_pack;
int count;
struct Item {
  int n;
  ~Item() { count += n; }
};
union Slot {
  Item v;
  Slot(int n) : v{n} {}
  ~Slot() {}
};
int main() {
  Slot x(23), y(19);
  end(&x.v, &y.v);
  return count;
}
