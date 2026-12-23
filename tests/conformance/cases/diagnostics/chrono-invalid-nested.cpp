/* cf-test
purpose = "Reject an invalid duration template argument."
clauses = ["time.duration"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <chrono>
using namespace std::chrono;
struct Epoch {};
duration<seconds> x; // cf-fail
