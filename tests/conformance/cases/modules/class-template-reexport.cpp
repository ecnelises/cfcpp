/* cf-test
purpose = "Restore a class template with a default type that goes through an alias and a re-exported primary."
clauses = ["module.reach", "module.import", "temp.inst", "temp.alias"]
mode = "run"
result = 42
units = ["units/parcels.cppm", "units/parcel_api.cppm"]
*/
import parcel_api;
int main() {
  Envelope<int> envelope{};
  static_assert(sizeof(envelope.packet.row.elements) == sizeof(int) * 3);
  envelope.packet.item.value = 40;
  envelope.packet.row.elements[2] = 2;
  return envelope.packet.item.value + envelope.packet.row.elements[2];
}
