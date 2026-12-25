/* cf-test
purpose = "A bound class template in the field type does not make the original name visible."
clauses = ["module.reach", "module.import", "temp.inst"]
mode = "diagnose"
code = "E.template"
units = ["units/parcels.cppm"]
*/
import parcels;
parcel::Packet<int> packet{};
detail::Item<int> item; // cf-fail
