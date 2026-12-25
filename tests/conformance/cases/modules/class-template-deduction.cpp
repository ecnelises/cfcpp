/* cf-test
purpose = "Use aggregate deduction guides of an imported class and an alias, including a member whose type is itself a specialization."
clauses = ["module.import", "over.match.class.deduct", "temp.deduct.type"]
mode = "run"
result = 42
units = ["units/parcels.cppm"]
*/
import parcels;
using namespace parcel;
int main() {
  Twin pair{20, 22};
  Duo other{.a = 17, .b = 25};
  Crate copy{Box{pair.a}, Box{other.b - 3}};
  return copy.left.value + copy.right.value;
}
