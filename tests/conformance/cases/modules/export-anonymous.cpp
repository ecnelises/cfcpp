/* cf-test
purpose = "An unnamed namespace cannot contain an export declaration"
clauses = ["module.interface"]
mode = "diagnose"
code = "E.module.export"
*/
export module nested;
namespace {
export int value; // cf-fail
}
