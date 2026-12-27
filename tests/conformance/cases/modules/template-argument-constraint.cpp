/* cf-test
purpose = "Reject a more restrictive imported argument template even if the applied type satisfies both constraints."
clauses = ["temp.arg.template", "temp.constr.order", "module.interface"]
mode = "diagnose"
code = "E.template"
units = ["units/semantic_concept_id.cppm"]
*/
import semantic_concept_id;
using Wrong = AcceptWide<VeryWideBox>; // cf-fail
