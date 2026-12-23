/* cf-test
purpose = "Reject an invalid time point duration."
clauses = ["time.point"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <chrono>
using namespace std::chrono;
struct Epoch {};
time_point<Epoch, int> x; // cf-fail
