/* cf-test
purpose = "Substitute a fixed non-exported type, non-exported class template and a dependent array field in an imported class."
clauses = ["module.reach", "module.import", "temp.inst"]
mode = "run"
result = 42
units = ["units/parcels.cppm"]
*/
import parcels;
int main() {
  const parcel::Packet<int> p{{10}, {11}, {{0, 20}}, 0};
  static_assert(sizeof(p.row) == 2 * sizeof(int));
  parcel::Slot<int> s{p.header.key + p.item.value};
  return s.value + p.row.elements[1] + ++p.visits;
}
